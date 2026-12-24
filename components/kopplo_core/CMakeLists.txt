idf_component_register(SRCS "src/api.cpp" "src/automations.cpp" "src/ble.cpp" "src/catalog.cpp" "src/core.cpp" "src/energy.cpp" "src/entity.cpp" "src/finder.cpp" "src/firmware.cpp" "src/history.cpp" "src/journal.cpp" "src/link.cpp" "src/mcp.cpp" "src/modbus.cpp" "src/package.cpp" "src/script.cpp" "src/sweep.cpp" "src/updates.cpp"
                       INCLUDE_DIRS "include" REQUIRES lua arduinojson PRIV_REQUIRES lwip)
target_compile_options(${COMPONENT_LIB} PRIVATE -fexceptions)
