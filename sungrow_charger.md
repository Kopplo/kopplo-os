**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Prerequisites

Connect the charger to the network, or its RS485 to an adapter. The charger must be in the working mode *EMS* or *Network*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Charging power** (W)
- **Energy this time** (kWh)
- **Status**

**Switches**

- **Charge**

**Numbers**

- **Charging current**: 6 to 32 A

## Differences from Home Assistant

Home Assistant has no own integration. The integration *Sungrow* here is for the inverter.
