# Chint DTSU666

**In Home Assistant:** [Modbus](https://www.home-assistant.io/integrations/modbus/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Energy bought (kWh), Energy sold (kWh), Voltage, phase 1 to 3 (V), Current, phase 1 to 3 (A), Power (W), Power, phase 1 to 3 (W), Frequency (Hz).

It only reads; nothing can be changed.

**An idea:** Keep the house below its main fuse, and use what the sun gives instead of selling it.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The meter has RS485 and needs an adapter to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), leave that setting on; when it is a real Modbus gateway, turn it off. A meter that already serves an inverter has only one RS485 port: read the inverter instead.

## Compared with Home Assistant

Home Assistant reads such a meter through its *Modbus* integration, where every register is written by hand in YAML. Here you only choose the meter.
