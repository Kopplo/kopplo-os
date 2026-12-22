#pragma once
#include <string>
#include "kopplo/api.h"

// Everything outside the core: one small function per job.
void board_init();                                     // power and pins, before the network
kopplo::Platform &esp_platform();
bool storage_mount(std::string &err);

void network_start(bool setup_network);                // joins the saved Wi-Fi and/or opens "Kopplo setup"
bool network_join(const std::string &ssid, const std::string &password, std::string &err);
std::string network_info();                            // JSON members
void network_check(bool setup_done);                   // now and then: opens or closes the setup network

void web_start(kopplo::Core &core, kopplo::Api &api);
