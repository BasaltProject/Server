basalt_wasm_host_registry(_wasm_imports
    DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/wasm
    PREFIX WasmImports
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/WasmImportsRegistry.cpp
    INCLUDES WasmState.hpp
    NAMESPACE basalt::server::plugins::wasm
    ENTRY "void addAllImports(State& state, std::vector<abi::HostImport>& out)"
    DECLARE "void add@Area@Imports(State& state, std::vector<abi::HostImport>& out)"
    CALL "add@Area@Imports(state, out)")

basalt_embed_text(server-plugins-lua-prelude
    NAMESPACE basalt::server::plugins::lua
    HEADER LuaPrelude.hpp
    SUFFIX Text
    FILES
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/prelude.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/storage.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/worlds.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/entities.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/inventory.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/hud.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/ui.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/items.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/packets.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/services.lua
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/control.lua)

basalt_module(server-plugins
    SOURCES
        src/PluginEvents.cpp
        src/PluginEventTypes.cpp
        src/PluginHookEventTypes.cpp
        src/PluginMechanics.cpp
        src/PluginChannelHost.cpp
        src/PluginConfig.cpp
        src/PluginHost.cpp
        src/PluginHostWasm.cpp
        src/wasm/WasmEntities.cpp
        src/wasm/WasmPlugin.cpp
        src/wasm/WasmState.cpp
        src/PluginHostRuns.cpp
        src/PluginDatafix.cpp
        src/lua/LuaHost.cpp
        src/PluginFiles.cpp
        src/PluginPermissions.cpp
        src/PluginPacketRegistry.cpp
        src/PluginRegistrations.cpp
        src/PluginSurfaces.cpp
        ${_wasm_imports}
    DEPENDS basalt::metamorph-datafix basalt::server-entity basalt::server-registry basalt::server-world basalt::wire-auth basalt::wire-common basalt::wire-io basalt::wire-nbt basalt::wire-plugins basalt::wire-wasm basalt::wire-lua
    PRIVATE_DEPENDS basalt::server-plugins-lua-prelude
)

basalt_test(server-plugins-event-types-test
    SOURCES
        test/PluginEventTypesTest.cpp
    DEPENDS basalt::server-plugins
)

basalt_test(server-plugins-events-test
    SOURCES
        test/PluginEventsTest.cpp
    DEPENDS basalt::server-plugins
)

basalt_test(server-plugins-text-test
    SOURCES
        test/PluginTextTest.cpp
    DEPENDS basalt::server-plugins
)

target_compile_definitions(server-plugins-text-test
    PRIVATE BASALT_TEST_SCRATCH_DIR="${CMAKE_CURRENT_BINARY_DIR}/test-data"
)

basalt_test(server-plugins-wasm-text-test
    SOURCES
        test/WasmTextTest.cpp
    DEPENDS basalt::server-plugins
)

target_compile_definitions(server-plugins-wasm-text-test
    PRIVATE BASALT_TEST_SCRATCH_DIR="${CMAKE_CURRENT_BINARY_DIR}/test-data"
)

basalt_test(server-plugins-wasm-values-test
    SOURCES
        test/WasmValuesTest.cpp
    DEPENDS basalt::server-plugins
)
