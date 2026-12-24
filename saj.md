**In Home Assistant:** [home-assistant-saj-h2-modbus](https://github.com/stanus74/home-assistant-saj-h2-modbus), from the community  
**Compared with:** version 3.1.5 (`407f249`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

SAJ H2 hybrid inverters over Modbus.

## Prerequisites

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Power from the battery** (W)
- **Power from the grid** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Battery** (%)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community reads the same registers. Reading only.
