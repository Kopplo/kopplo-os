// Asks every address on the home network whether a known device lives there, for devices that do not
// make themselves known. Only when the owner asks for it: it takes up to a minute.
#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "kopplo/finder.h"

namespace kopplo {

// `own`: this hub's address, as a number (192.168.1.5 = 0xC0A80105). All 254 addresses that begin the same are asked.
// `questions`: "GET /shelly mac": who answers this with JSON that has "mac" in it. Blocks, so on a thread of its own.
std::vector<Neighbour> sweep(uint32_t own, const std::vector<std::string> &questions, uint16_t port = 80, uint32_t wait_ms = 900);

}  // namespace kopplo
