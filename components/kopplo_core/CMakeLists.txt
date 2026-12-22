idf_component_register(SRCS "src/api.cpp" "src/core.cpp" "src/entity.cpp" "src/package.cpp" "src/script.cpp"
                       INCLUDE_DIRS "include" REQUIRES lua arduinojson)
target_compile_options(${COMPONENT_LIB} PRIVATE -fexceptions)
