**In Home Assistant:** [homeassistant-solax-modbus](https://github.com/wills106/homeassistant-solax-modbus), from the community  
**Compared with:** version 2026.12.01 (`b561cd2`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Prerequisites

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power from the inverter** (W)
- **Power from the grid** (W)
- **Solar power, string 1 to 2** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Solar power** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community integrations *Solarman* and *SolaX Modbus* read the same registers. Reading only.
