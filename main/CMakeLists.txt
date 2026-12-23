idf_build_get_property(target IDF_TARGET)
set(wifi)
if(target STREQUAL "esp32p4")                           # its Wi-Fi is on a second chip
  set(wifi espressif__esp_hosted espressif__esp_wifi_remote)
endif()

idf_component_register(SRCS "main.cpp" "platform_esp.cpp" "network.cpp" "web.cpp" "tailscale.cpp" "board.cpp" "card.cpp" "screen.cpp" "firmware.cpp"
                       PRIV_REQUIRES kopplo_core kopplo_screen arduinojson nvs_flash esp_http_client esp_http_server esp-tls mbedtls
                                     esp_wifi esp_netif lwip esp_event app_update esp_timer esp_psram esp_driver_i2c spi_flash
                                     esp_lcd esp_driver_ledc esp_driver_ppa esp_mm esp_hw_support fatfs sdmmc esp_driver_sdspi esp_driver_spi esp_driver_gpio
                                     joltwallet__littlefs espressif__mdns microlink ${wifi})
target_compile_options(${COMPONENT_LIB} PRIVATE -fexceptions)
idf_component_get_property(esp_lcd esp_lcd COMPONENT_DIR)
target_include_directories(${COMPONENT_LIB} PRIVATE ${esp_lcd}/priv_include)               # esp_async_fbcpy.h, for main/screen.cpp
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

# The words of the hub's own screen
set(screen_json ${CMAKE_CURRENT_BINARY_DIR}/screen.json)
file(GLOB screen_code CONFIGURE_DEPENDS ${root}/components/kopplo_screen/src/*.cpp)
add_custom_command(OUTPUT ${screen_json} DEPENDS ${root}/web/index.html ${root}/tools/page.py ${languages} ${screen_code} VERBATIM
  COMMAND ${python} ${root}/tools/page.py --screen ${screen_json})
add_custom_target(kopplo_screen_words DEPENDS ${screen_json})
target_add_binary_data(${COMPONENT_LIB} ${screen_json} TEXT DEPENDS kopplo_screen_words)
if(KOPPLO_SCREEN_TEST)                                  # tools/build.py <board> -DKOPPLO_SCREEN_TEST=1: measures the screen, =2: the touches
  target_compile_definitions(${COMPONENT_LIB} PRIVATE KOPPLO_SCREEN_TEST=${KOPPLO_SCREEN_TEST})
endif()

if(KOPPLO_TEST_KEY)                                     # a public key (PEM) and an address, to try updates before they are released
  file(READ ${KOPPLO_TEST_KEY} test_key)
  string(REPLACE "\n" "\\n" test_key "${test_key}")
  file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/test_key.h "#define KOPPLO_TEST_KEY \"${test_key}\"\n#define KOPPLO_TEST_PLACE \"${KOPPLO_TEST_PLACE}\"\n")
  target_compile_definitions(${COMPONENT_LIB} PRIVATE KOPPLO_TEST_UPDATES KOPPLO_TEST_CRASH=$<BOOL:${KOPPLO_TEST_CRASH}>)
  target_include_directories(${COMPONENT_LIB} PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
endif()
if(KOPPLO_TEST_BLUETOOTH)
  target_compile_definitions(${COMPONENT_LIB} PRIVATE KOPPLO_TEST_BLUETOOTH)
endif()

# The packages come along, compressed, so the hub can offer them without internet. None is installed.
file(GLOB_RECURSE package_files CONFIGURE_DEPENDS ${root}/integrations/* ${root}/addons/*)
set(packages_gz ${CMAKE_CURRENT_BINARY_DIR}/packages.json.gz)
set(digests ${CMAKE_CURRENT_BINARY_DIR}/digests.txt)
add_custom_command(OUTPUT ${packages_gz} ${digests} DEPENDS ${root}/tools/pack.py ${package_files} VERBATIM
  COMMAND ${python} ${root}/tools/pack.py --bundle ${CMAKE_CURRENT_BINARY_DIR})
add_custom_target(kopplo_packages DEPENDS ${packages_gz} ${digests})
target_add_binary_data(${COMPONENT_LIB} ${packages_gz} BINARY DEPENDS kopplo_packages)
target_add_binary_data(${COMPONENT_LIB} ${digests} TEXT DEPENDS kopplo_packages)
