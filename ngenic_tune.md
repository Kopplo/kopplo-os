**In Home Assistant:** [ngenic-hass-platform](https://github.com/sfalkman/ngenic-hass-platform), from the community  
**Compared with:** the version of December 2026 (`ce9431b`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

Make an API token at https://developer.ngenic.se with your Ngenic login and copy it here.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)
- **Outdoor** (°C)
- **Outdoor temperature the heat pump is told** (°C)

**Numbers**

- **Wanted temperature**: 10 to 28 °C

## Differences from Home Assistant

The community integration *Ngenic* asks the same service. Ngenic's electricity meter Track and the holiday setting are left out.
