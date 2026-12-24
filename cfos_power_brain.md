**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Prerequisites

Turn on the Modbus server in the wallbox under *Configuration*; it uses port 4701.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Charging power** (W)
- **Current, phase 1 to 3** (A)
- **Status**

**Switches**

- **Charging allowed**

**Numbers**

- **Charging current**: 6 to 32 A

## Differences from Home Assistant

Home Assistant has no own integration; the community has one for the wallbox's web interface.
