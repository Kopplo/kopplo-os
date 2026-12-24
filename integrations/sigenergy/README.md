# Sigenergy

**In Home Assistant:** [Sigenergy-Local-Modbus](https://github.com/TypQxQ/Sigenergy-Local-Modbus), from the community  
**Compared with:** version 2.1.1 (`195226d`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Power from the grid (W), Battery (%), Solar power (W), Power from the battery (W), Energy bought (kWh), Energy sold (kWh), Power to the house (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. An installer turns on the Modbus TCP server in mySigen.

## Compared with Home Assistant

Home Assistant has no own integration; the community's *Sigenergy Local Modbus* uses the same registers and shows several hundred values more. Reading only here.
