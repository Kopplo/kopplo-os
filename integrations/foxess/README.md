# FoxESS

**In Home Assistant:** [foxess_modbus](https://github.com/nathanmarlor/foxess_modbus), from the community  
**Tried on a real device:** not yet

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The number of the inverter is usually 247.

## Compared with Home Assistant

Home Assistant has no own integration for FoxESS over Modbus; *foxess_modbus* of the community reads the same registers and knows more models. Here the mode and the reserve can be changed.
