# Heatit WiFi6 thermostat

**In Home Assistant:** [heatit_wifi6](https://github.com/mattik-gh/heatit_wifi6), from the community  
**Compared with:** version 2.1.0 (`b4d7bc8`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Room (°C), Floor (°C), External sensor (°C), Power (W), Energy (kWh).

**You can change:** Mode (Off, Heat, Cool, Eco), Wanted temperature (5 to 35 °C), Eco temperature (5 to 35 °C).

**An idea:** Lower the heating in the expensive hours, or while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The WiFi6 thermostat must be on the same network as the hub. Give it a fixed address in the router.

## Compared with Home Assistant

The community integration *Heatit WiFi6* asks the same address on the thermostat. Heatit's Z-Wave and Zigbee thermostats need a bridge: use the integration *MQTT* with Zigbee2MQTT or Z-Wave JS UI.
