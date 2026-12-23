# Lambda and Zewotherm heat pumps

## Before you start

Turn on Modbus TCP in the heat pump's display and give it a fixed address. For the solar surplus the installer chooses *E-Manager, Modbus client* as the source.

## Compared with Home Assistant

The community integration *Lambda heat pumps* reads the same registers and finds out how many modules there are. This one covers one heat pump, one tank, one buffer and one heating circuit. The heat pump forgets the solar surplus after a few minutes, so the hub repeats it every minute. Change settings with care: a heat pump answers slowly, and small steps are best. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
