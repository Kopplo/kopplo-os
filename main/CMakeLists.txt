idf_build_get_property(target IDF_TARGET)
set(wifi)
if(target STREQUAL "esp32p4")                           # its Wi-Fi is on a second chip
  set(wifi espressif__esp_hosted espressif__esp_wifi_remote)
endif()

idf_component_register(SRCS "main.cpp" "platform_esp.cpp" "network.cpp" "web.cpp" "tailscale.cpp" "board.cpp"
                       PRIV_REQUIRES kopplo_core arduinojson nvs_flash esp_http_client esp_http_server esp-tls mbedtls
                                     esp_wifi esp_netif lwip esp_event app_update esp_timer esp_psram esp_driver_i2c spi_flash
                                     joltwallet__littlefs espressif__mdns microlink ${wifi})
target_compile_options(${COMPONENT_LIB} PRIVATE -fexceptions)
target_add_binary_data(${COMPONENT_LIB} ${CMAKE_CURRENT_LIST_DIR}/../docs/packages.md TEXT)       # the AI reads it

# The web page is one file with all languages, stored compressed.
set(root ${CMAKE_CURRENT_LIST_DIR}/..)
set(page_gz ${CMAKE_CURRENT_BINARY_DIR}/index.html.gz)
file(GLOB languages CONFIGURE_DEPENDS ${root}/web/lang/*.json)
idf_build_get_property(python PYTHON)
add_custom_command(OUTPUT ${page_gz} DEPENDS ${root}/web/index.html ${root}/tools/page.py ${languages} VERBATIM
  COMMAND ${python} ${root}/tools/page.py ${page_gz})
add_custom_target(kopplo_page DEPENDS ${page_gz})
target_add_binary_data(${COMPONENT_LIB} ${page_gz} BINARY DEPENDS kopplo_page)

# The packages come along, compressed, so the hub can offer them without internet. None is installed.
file(GLOB_RECURSE package_files CONFIGURE_DEPENDS ${root}/integrations/* ${root}/addons/*)
set(packages_gz ${CMAKE_CURRENT_BINARY_DIR}/packages.json.gz)
set(digests ${CMAKE_CURRENT_BINARY_DIR}/digests.txt)
add_custom_command(OUTPUT ${packages_gz} ${digests} DEPENDS ${root}/tools/pack.py ${package_files} VERBATIM
  COMMAND ${python} ${root}/tools/pack.py --bundle ${CMAKE_CURRENT_BINARY_DIR})
add_custom_target(kopplo_packages DEPENDS ${packages_gz} ${digests})
target_add_binary_data(${COMPONENT_LIB} ${packages_gz} BINARY DEPENDS kopplo_packages)
target_add_binary_data(${COMPONENT_LIB} ${digests} TEXT DEPENDS kopplo_packages)
