**In Home Assistant:** [Fumis](https://www.home-assistant.io/integrations/fumis/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

The MAC address and the PIN stand on a label on the WiRCU box or on its manual. The stove must already be connected with the maker's app. Lighting a stove from afar is only wise when it is clean, filled and nobody can leave things in front of it.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Room temperature** (°C)
- **Combustion chamber** (°C)
- **Heating power** (kW)
- **Fuel left** (%)
- **Time burning** (h)
- **Time to service** (h)
- **Times lit**
- **Failed starts**
- **Times overheated**
- **Fault code**

**Binary sensors**

- **Fault**: on when something is wrong
- **Notice**: on when something is wrong

**Switches**

- **On**
- **Saving mode**
- **Week timer**

**Numbers**

- **Set temperature**: 10 to 35 °C
- **Power level**: 1 to 5

## Differences from Home Assistant

Most of what Home Assistant offers: on and off, temperatures, power level, saving mode, week timer, fuel, faults and counters. A delayed start or stop and setting the clock are left out; use an automation instead.
