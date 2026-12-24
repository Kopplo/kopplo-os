# Swegon CASA

**In Home Assistant:** [swegon_modbus](https://github.com/majorfrog/swegon_modbus), from the community  
**Compared with:** version 0.0.4 (`1bd6508`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Change the filter, Alarm, Outdoor air (°C), Supply air (°C), Extract air (°C), Exhaust air (°C), Room (°C), CO2 (ppm), Humidity (%), Status, Supply fan (%), Extract fan (%).

**You can change:** Mode (Stopped, Away, Home, Boost, Travelling), Travelling mode (on and off), Temperature (13 to 25 °C), Fireplace (on and off).

**An idea:** Air more when the humidity or the carbon dioxide rises, and less while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The unit needs Swegon's Modbus accessory (RS485). Connect it to an adapter for the network: speed 38400, no parity, 1 stop bit from the factory; the bus number is set in the user panel.

## Compared with Home Assistant

There are community projects for the same registers but no integration in Home Assistant itself. The automatic functions for humidity and CO2 are set on the unit's panel.
