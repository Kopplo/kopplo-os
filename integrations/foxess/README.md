# FoxESS

**In Home Assistant:** [foxess_modbus](https://github.com/nathanmarlor/foxess_modbus), from the community  
**Compared with:** the version of December 2026 (`94252f0`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power, string 1 to 2 (W), Power from the grid, phase 1 to 3 (W), Power from the battery (W), Battery (%), Energy bought (kWh), Solar power (W), Power from the grid (W).

**You can change:** Mode (Self use, Feed-in first, Back-up), Keep in the battery (10 to 100 %).

**An idea:** Charge the battery in the cheap hours and use it in the expensive ones.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The number of the inverter is usually 247.

## Compared with Home Assistant

Home Assistant has no own integration for FoxESS over Modbus; *foxess_modbus* of the community reads the same registers and knows more models. Here the mode and the reserve can be changed.
