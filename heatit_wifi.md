**In Home Assistant:** [heatit_wifi6](https://github.com/mattik-gh/heatit_wifi6), from the community  
**Compared with:** version 2.1.0 (`b4d7bc8`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Heatit WiFi6 floor heating thermostats over the home network.

## Prerequisites

The WiFi6 thermostat must be on the same network as the hub. Give it a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Room** (°C)
- **Floor** (°C)
- **External sensor** (°C)
- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.

**Numbers**

- **Wanted temperature**: 5 to 35 °C
- **Eco temperature**: 5 to 35 °C

**Selects**

- **Mode**: Off, Heat, Cool, Eco

## Differences from Home Assistant

The community integration *Heatit WiFi6* asks the same address on the thermostat. Heatit's Z-Wave and Zigbee thermostats need a bridge: use the integration *MQTT* with Zigbee2MQTT or Z-Wave JS UI.
