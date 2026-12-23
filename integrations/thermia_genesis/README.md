# Thermia Genesis

## Before you start

Turn on the BMS connection in the heat pump's service menu and choose Modbus TCP. The heat pump needs a network cable.

## Compared with Home Assistant

The community integration *Thermia Genesis* reads the same registers. Heat pumps with *Thermia Online* that lack Modbus are not covered. Extra mixing valves, pool and gear limits are left out. Change settings with care: a heat pump answers slowly, and small steps are best. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
