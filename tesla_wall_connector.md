**In Home Assistant:** [Tesla Wall Connector](https://www.home-assistant.io/integrations/tesla_wall_connector/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Prerequisites

The third generation Wall Connector with Wi-Fi. Find its address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Energy this time** (kWh)
- **Charging current** (A)
- **Mains voltage** (V)
- **Mains frequency** (Hz)
- **Temperature of the handle** (°C)
- **Temperature of the circuit board** (°C)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Times charged**

**Binary sensors**

- **Car connected**: on when plugged in
- **Charging**: on when there is power

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Tesla Wall Connector* integration reads the same two addresses. Like there it is reading only: the Wall Connector has no way to change the current from outside.
