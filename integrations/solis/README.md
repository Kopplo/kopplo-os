# Solis (Ginlong)

**In Home Assistant:** [solis-sensor](https://github.com/hultenvp/solis-sensor), from the community  
**Tried on a real device:** not yet

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The Solis data logger stick also answers on port 502 with some firmware. String inverters without a battery use other registers and are not in this integration yet.

## Compared with Home Assistant

Home Assistant has no own integration for Solis; the community reads the same registers. Reading only.
