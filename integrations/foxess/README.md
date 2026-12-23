# FoxESS

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The number of the inverter is usually 247.

## Compared with Home Assistant

Home Assistant has no own integration for FoxESS over Modbus; *foxess_modbus* of the community reads the same registers and knows more models. Here the mode and the reserve can be changed. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
