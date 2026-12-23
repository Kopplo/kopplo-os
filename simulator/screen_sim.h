#pragma once
#include <string>
#include "kopplo/api.h"
void screen_start(kopplo::Core &core, kopplo::Api &api, const char *languages);
void screen_touch(bool down, int x, int y);
std::string screen_picture(int &width, int &height, int &backlight);   // RGB565
int screen_check();
