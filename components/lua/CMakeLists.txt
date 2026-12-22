file(GLOB srcs "${CMAKE_CURRENT_LIST_DIR}/src/*.cpp")
idf_component_register(SRCS ${srcs} INCLUDE_DIRS "src")
target_compile_options(${COMPONENT_LIB} PRIVATE -fexceptions -Wno-error -w)
