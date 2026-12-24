# Only for boards with a screen; the rest leave it out because nothing calls it.
idf_component_register(SRCS "src/screen.cpp" "src/look.cpp" "src/mover.cpp" "src/glide.cpp" "src/panels.cpp" "src/tasks.cpp" "src/energy.cpp" "src/rules.cpp" "src/countries.cpp" "src/fonts.S" "src/memory.c"
                       INCLUDE_DIRS "include" REQUIRES kopplo_core arduinojson lvgl__lvgl PRIV_REQUIRES heap)
set_source_files_properties(src/fonts.S PROPERTIES COMPILE_OPTIONS "-I${CMAKE_CURRENT_LIST_DIR}/fonts"
  OBJECT_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/fonts/inter-400.ttf;${CMAKE_CURRENT_LIST_DIR}/fonts/inter-600.ttf")
target_compile_options(${COMPONENT_LIB} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fexceptions>)
# LVGL asks for these by name only, after this library has been searched.
target_link_libraries(${COMPONENT_LIB} INTERFACE "-u lv_malloc_core")
# Drawing is the one thing here that is worth more space for speed.
idf_component_get_property(lvgl lvgl__lvgl COMPONENT_LIB)
target_compile_options(${lvgl} PRIVATE -O2)
