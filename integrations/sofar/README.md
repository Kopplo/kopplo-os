# SofarSolar

**In Home Assistant:** [homeassistant-solax-modbus](https://github.com/wills106/homeassistant-solax-modbus), from the community  
**Tried on a real device:** not yet

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here.

## Compared with Home Assistant

Home Assistant has no own integration; the community integrations *Solarman* and *SolaX Modbus* read the same registers. Reading only.
