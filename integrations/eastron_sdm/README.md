# Eastron SDM630 and SDM72

**In Home Assistant:** [Modbus](https://www.home-assistant.io/integrations/modbus/)  
**Tried on a real device:** not yet

## Before you start

The meter has RS485 and needs an adapter to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), leave that setting on; when it is a real Modbus gateway, turn it off.

## Compared with Home Assistant

Home Assistant reads such a meter through its *Modbus* integration, where every register is written by hand in YAML. Here you only choose the meter.
