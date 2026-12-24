**In Home Assistant:** [Ouman EH-800](https://www.home-assistant.io/integrations/ouman_eh_800/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

The Ouman EH-800 heating controller, common in Finland.

## Prerequisites

The user name and the password are those of the controller's own web page. Reading works without them; changes need them.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outside temperature** (°C)
- **Flow temperature** (°C)
- **Flow temperature wanted** (°C)
- **Valve** (%)
- **State**

**Numbers**

- **Fine adjustment**: -4 to 4 °C
- **Lowest flow temperature**: 5 to 95 °C
- **Highest flow temperature**: 5 to 95 °C
- **Curve at -20 °C**: 0 to 99 °C
- **Curve at 0 °C**: 0 to 99 °C
- **Curve at 20 °C**: 0 to 99 °C

**Selects**

- **Runs**: Automatic, Normal temperature, Lower temperature, Much lower temperature, Off
- **Home or away**: Home, Away, Off

## Differences from Home Assistant

The same local service as Home Assistant's *Ouman EH-800*, for heating circuit 1 with a curve of three points. The second circuit, the relay and the curve of five points are not here.
