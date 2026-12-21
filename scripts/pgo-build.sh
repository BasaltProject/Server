#!/usr/bin/env bash
# Profile guided release build: instrument, train on a real server run, rebuild with the profile.
# Usage: BASALT_ACCEPT_EULA=true [SWARM=/path/to/BasaltSwarm] scripts/pgo-build.sh [build-dir]; SWARM adds 100 players.
# PGO_BUILD_TYPE (default RelWithDebInfo) and PGO_CMAKE_ARGS (extra configure arguments) let a release build reuse it.
set -euo pipefail

if [[ "${BASALT_ACCEPT_EULA:-}" != true ]]; then
    echo "Training runs a server: set BASALT_ACCEPT_EULA=true if you accept https://www.minecraft.net/en-us/eula" >&2
    exit 1
fi

source_dir=$(cd "$(dirname "$0")/.." && pwd)
build=$(realpath -m "${1:-$source_dir/build/pgo}")
train="$build/pgo-train"
port=${PGO_PORT:-25599}
profdata=${LLVM_PROFDATA:-$(command -v llvm-profdata || command -v llvm-profdata-19)}
build_type=${PGO_BUILD_TYPE:-RelWithDebInfo}
extra_args=${PGO_CMAKE_ARGS:-}

configure() {
    local debug_info=
    [[ "$build_type" = RelWithDebInfo ]] && debug_info=" -g"
    # shellcheck disable=SC2086
    cmake -S "$source_dir" -B "$build" -G Ninja -DCMAKE_BUILD_TYPE="$build_type" \
        -DCMAKE_C_COMPILER="${CC:-clang}" -DCMAKE_CXX_COMPILER="${CXX:-clang++}" \
        -DCMAKE_C_FLAGS="$1" -DCMAKE_CXX_FLAGS="$1" -DCMAKE_EXE_LINKER_FLAGS="$2" \
        -DCMAKE_INTERPROCEDURAL_OPTIMIZATION="$3" -DCMAKE_CXX_FLAGS_RELWITHDEBINFO="-O3${debug_info} -DNDEBUG" \
        -DCMAKE_C_FLAGS_RELWITHDEBINFO="-O3${debug_info} -DNDEBUG" -DCMAKE_CXX_FLAGS_RELEASE="-O3 -DNDEBUG" \
        -DCMAKE_C_FLAGS_RELEASE="-O3 -DNDEBUG" $extra_args
    cmake --build "$build" --target basalt-server
}

generate="-fprofile-generate=$build/pgo-raw"
configure "$generate" "$generate" OFF

rm -rf "$train" "$build/pgo-raw"
mkdir -p "$train"
printf 'server-port=%s\nonline-mode=false\nlevel-seed=12345\n' "$port" >"$train/server.properties"
server=$(find "$build/bin" -maxdepth 1 -name 'BasaltServer-*' -type f | head -n 1)

(
    cd "$train"
    swarm_pid=
    {
        until grep -q 'Done (' server.log 2>/dev/null; do sleep 1; done
        for x in 1024 1280; do
            for z in 1024 1280; do
                echo "forceload add $x $z $((x + 255)) $((z + 255))"
            done
        done
        sleep 90
        if [[ -n "${SWARM:-}" ]]; then
            "$SWARM" --ip "127.0.0.1:$port" --count 100 --delay 50 >swarm.log 2>&1 &
            swarm_pid=$!
            sleep 90
            kill "$swarm_pid" 2>/dev/null || true
            sleep 5
        fi
        echo stop
    } | "$server" --accept-eula >server.log 2>&1
)

"$profdata" merge -o "$build/basalt.profdata" "$build/pgo-raw"
use="-fprofile-use=$build/basalt.profdata -Wno-profile-instr-unprofiled -Wno-profile-instr-out-of-date -Wno-backend-plugin"
# ThinLTO needs lld to link the bitcode.
configure "$use" -fuse-ld=lld ON
echo "Profile guided binary in $build/bin"
