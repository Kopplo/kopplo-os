# Marstek Venus

**In Home Assistant:** [ha-marstek-local-api](https://github.com/jaapp/ha-marstek-local-api), from the community  
**Compared with:** version 1.2.0.rc7 (`624881c`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery (%), Power from the battery (W), Charged in total (kWh), Discharged in total (kWh).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. This is for the first and second generation of the Venus E.

## Compared with Home Assistant

Home Assistant has no own integration; the community reads the same registers. Reading only.
