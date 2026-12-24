**In Home Assistant:** [Sigenergy-Local-Modbus](https://github.com/TypQxQ/Sigenergy-Local-Modbus), from the community  
**Compared with:** version 2.1.1 (`195226d`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Prerequisites

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. An installer turns on the Modbus TCP server in mySigen.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power from the grid** (W)
- **Battery** (%)
- **Solar power** (W)
- **Power from the battery** (W)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Power to the house** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community's *Sigenergy Local Modbus* uses the same registers and shows several hundred values more. Reading only here.
