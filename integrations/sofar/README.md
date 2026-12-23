# SofarSolar

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here.

## Compared with Home Assistant

Home Assistant has no own integration; the community integrations *Solarman* and *SolaX Modbus* read the same registers. Reading only. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
