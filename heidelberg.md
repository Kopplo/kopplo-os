**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Prerequisites

The Energy Control has RS485: connect it to an adapter for the network and give the charger a bus number with its switches; speed 19200, even parity. The Amperfied connect.home has a network socket and the number 255.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Current, phase 1 to 3** (A)
- **Temperature of the electronics** (°C)
- **Voltage, phase 1 to 3** (V)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.

**Numbers**

- **Highest current**: 0 to 16 A

## Differences from Home Assistant

Home Assistant has no own integration; the community reads the same registers. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. The charger stops when nobody asks it for 15 seconds after it has been set so, which is why the hub reads every 10 seconds.
