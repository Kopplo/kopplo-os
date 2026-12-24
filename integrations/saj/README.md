# SAJ H2

**In Home Assistant:** [home-assistant-saj-h2-modbus](https://github.com/stanus74/home-assistant-saj-h2-modbus), from the community  
**Compared with:** version 3.1.5 (`407f249`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Power from the battery (W), Power from the grid (W), Solar energy in total (kWh), Discharged in total (kWh), Battery (%).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here.

## Compared with Home Assistant

Home Assistant has no own integration; the community reads the same registers. Reading only.
