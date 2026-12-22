#pragma once
#include <string>
#include "kopplo/api.h"

// Everything outside the core: one small function per job.
void board_init();                                     // power and pins, before the network
kopplo::Platform &esp_platform();
bool storage_mount(std::string &err);

// All on the core's thread.
void network_start(bool setup_network);                // joins the saved Wi-Fi and/or opens "Kopplo setup"
bool network_join(const std::string &ssid, const std::string &password, std::string &err);
std::string network_info();                            // JSON members
std::string network_list();                            // JSON: the Wi-Fi networks around; looks again as well
bool network_online();                                 // from any thread
void network_forget();
uint32_t network_check();                              // does what is due; call again within this many ms

void web_start(kopplo::Core &core, kopplo::Api &api);
