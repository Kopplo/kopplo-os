**In Home Assistant:** [homeassistant-solax-modbus](https://github.com/wills106/homeassistant-solax-modbus), from the community  
**Compared with:** version 2026.12.01 (`b561cd2`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Prerequisites

The charger has RS485: connect it to an adapter for the network; speed 9600. Its number is usually 70.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Status**

**Numbers**

- **Charging current**: 6 to 32 A

**Selects**

- **Mode**: Stop, Fast, Eco, Green

## Differences from Home Assistant

Home Assistant's *SolaX Power* integration does not include the charger; the community integration *SolaX Modbus* reads the same registers.
