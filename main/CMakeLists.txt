idf_build_get_property(target IDF_TARGET)
set(wifi)
if(target STREQUAL "esp32p4")                           # its Wi-Fi is on a second chip
  set(wifi espressif__esp_hosted espressif__esp_wifi_remote)
endif()

idf_component_register(SRCS "main.cpp" "platform_esp.cpp" "network.cpp" "web.cpp" "board.cpp"
                       PRIV_REQUIRES kopplo_core arduinojson nvs_flash esp_http_client esp_http_server esp-tls mbedtls
                                     esp_wifi esp_netif esp_event app_update esp_timer esp_psram esp_driver_i2c spi_flash
                                     joltwallet__littlefs ${wifi})
target_compile_options(${COMPONENT_LIB} PRIVATE -fexceptions)

# The web page is one file, stored compressed.
set(page ${CMAKE_CURRENT_LIST_DIR}/../web/index.html)
set(page_gz ${CMAKE_CURRENT_BINARY_DIR}/index.html.gz)
idf_build_get_property(python PYTHON)
add_custom_command(OUTPUT ${page_gz} DEPENDS ${page} VERBATIM
  COMMAND ${python} -c "import gzip,sys;open(sys.argv[2],'wb').write(gzip.compress(open(sys.argv[1],'rb').read(),9,mtime=0))" ${page} ${page_gz})
add_custom_target(kopplo_page DEPENDS ${page_gz})
target_add_binary_data(${COMPONENT_LIB} ${page_gz} BINARY DEPENDS kopplo_page)
