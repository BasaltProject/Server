#!/usr/bin/env bash
# Usage: prune-pr-caches.sh [--dry-run]
# Deletes every cache of a closed pull request, and all but the newest of each kind while it is open.
set -euo pipefail

dry_run=false
[[ "${1:-}" = --dry-run ]] && dry_run=true
repo="${GITHUB_REPOSITORY:?GITHUB_REPOSITORY}"

list="$(gh api --paginate "repos/$repo/actions/caches?per_page=100&sort=created_at&direction=desc" --jq '
    .actions_caches[] | select(.ref | test("^refs/pull/[0-9]+/merge$"))
    | [.id, (.ref | split("/")[2]), .size_in_bytes, .version, .key] | @tsv')"

declare -A states kept
count=0
bytes=0
while IFS=$'\t' read -r id pull size version key; do
    [[ -n "$id" ]] || continue
    if [[ -z "${states[$pull]:-}" ]]; then
        states[$pull]="$(gh api "repos/$repo/pulls/$pull" --jq .state)"
    fi
    # The keys end in the time or the commit they were saved at.
    kind="$pull $version $(sed -E 's/-([0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9:.]+Z|[0-9a-f]{40})$//' <<<"$key")"
    if [[ "${states[$pull]}" = open && -z "${kept[$kind]:-}" ]]; then
        kept[$kind]=1
        continue
    fi
    echo "#$pull (${states[$pull]}): $key"
    if [[ "$dry_run" = false ]] && ! gh api -X DELETE "repos/$repo/actions/caches/$id" >/dev/null; then
        echo "::warning::could not delete cache $id"
        continue
    fi
    count=$((count + 1))
    bytes=$((bytes + size))
done <<<"$list"
echo "$count cache(s), $((bytes / 1000000)) MB, dry run: $dry_run"
