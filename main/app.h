#pragma once
#include <string>
#include "kopplo/api.h"

// Everything outside the core: one small function per job.
void board_init();                                     // power and pins, before the network
void *board_i2c();                                     // the bus with the board's small chips, or null
void screen_start(kopplo::Core &core, kopplo::Api &api);   // the hub's own screen, where there is one; before api.start()
kopplo::Platform &esp_platform();
bool storage_mount(std::string &err);
void card_start(kopplo::Core &core);                    // history on the storage and the memory card; after the network
std::string board_load();                              // JSON members: processor, memory, storage
std::vector<int> board_busy();                         // the same since the last time, for the log

// All on the core's thread.
void network_start(bool setup_network);                // joins the saved Wi-Fi and/or opens "Kopplo setup"
bool network_join(const std::string &ssid, const std::string &password, std::string &err);
void network_look(kopplo::Core &core, const std::vector<std::string> &services);   // answers to core.finder
void network_search(kopplo::Core &core, const std::vector<std::string> &questions);
std::string network_info();                            // JSON members
std::string network_list();                            // JSON: the Wi-Fi networks around; looks again as well
bool network_online();                                 // from any thread
bool network_stuck();                                  // the radio chip has not answered for minutes: only a restart helps
void network_forget();
uint32_t network_check();                              // does what is due; call again within this many ms

// Access from outside, through the owner's Tailscale network. On the core's thread.
void tailscale_start();
void tailscale_check();
bool tailscale_set(bool on, const std::string &key, std::string &err);      // takes effect after a restart
void tailscale_forget();
std::string tailscale_info();                          // JSON members

// The hub's own software, see kopplo/firmware.h. On the core's thread.
void firmware_start(kopplo::Core &core);
void firmware_check(bool well);                        // a new version is kept only when it does well

void web_start(kopplo::Core &core, kopplo::Api &api);
std::string shipped_packages(const std::string &part);      // "index" or a category, as it came with the firmware
