**In Home Assistant:** [Mill](https://www.home-assistant.io/integrations/mill/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Mill heaters of the third generation and the Mill Wi-Fi socket over the home network.

## Prerequisites

Only heaters of the third generation have a connection at home. In the Mill app, open the heater's settings and turn on *Local API*, then look up its address there. Add this integration once for each heater.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Power** (W)
- **Heats at** (%)

**Numbers**

- **Wanted temperature**: 5 to 35 °C

**Selects**

- **Mode**: On, Weekly program, The heater's own, Off

## Differences from Home Assistant

The same local connection as in Home Assistant's *Mill* integration. Heaters of the first and second generation go only through Mill's cloud, which this one does not use. Calibration and limits are left out.
