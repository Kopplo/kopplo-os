**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Prerequisites

Turn on Modbus TCP in the charger's web page, under *Network*, *HEMS*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Current, phase 1 to 3** (A)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Charging time** (s)

**Numbers**

- **Highest current**: 0 to 32 A

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Webasto Next Modbus* reads the same registers. A charger that speaks OCPP can use the integration *OCPP charger* instead. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. Without contact the charger goes back to its own failsafe current; the hub therefore repeats the order and the life sign every 15 seconds.
