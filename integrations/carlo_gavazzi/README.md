# Carlo Gavazzi EM24 and EM340

**In Home Assistant:** [Modbus](https://www.home-assistant.io/integrations/modbus/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Voltage, phase 1 to 3 (V), Current, phase 1 to 3 (A), Power, phase 1 to 3 (W), Power (W), Energy bought (kWh), Energy sold (kWh).

It only reads; nothing can be changed.

**An idea:** Keep the house below its main fuse, and use what the sun gives instead of selling it.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Choose the right family, because the energy stands in different places. The meter has RS485 and needs an adapter to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), leave that setting on; when it is a real Modbus gateway, turn it off.

## Compared with Home Assistant

Home Assistant reads such a meter through its *Modbus* integration, where every register is written by hand in YAML. Here you only choose the meter.
