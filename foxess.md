**In Home Assistant:** [foxess_modbus](https://github.com/nathanmarlor/foxess_modbus), from the community  
**Compared with:** the version of December 2026 (`94252f0`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

FoxESS hybrid inverters of the H3 and H1 families over Modbus.

## Prerequisites

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The number of the inverter is usually 247. Choose your model in the settings.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power, string 1 to 2** (W)
- **Power from the grid, phase 1 to 3** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Solar power** (W)
- **Power from the grid** (W)

**Numbers**

- **Keep in the battery**: 10 to 100 %

**Selects**

- **Mode**: Self use, Feed-in first, Back-up

## Differences from Home Assistant

Home Assistant has no own integration for FoxESS over Modbus; *foxess_modbus* of the community reads the same registers and knows more models. Here the mode and the reserve can be changed.
