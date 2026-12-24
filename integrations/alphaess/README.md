# AlphaESS

**In Home Assistant:** [homeassistant-alphaESS](https://github.com/CharlesGillanders/homeassistant-alphaESS), from the community  
**Compared with:** version 0.9.0 (`15235e4`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Energy sold (kWh), Energy bought (kWh), Power from the grid (W), Battery (%), Charged in total (kWh), Discharged in total (kWh), Power from the battery (W), Solar power, string 1 to 2 (W), Solar energy in total (kWh), Solar power (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. The number of the system is usually 85.

## Compared with Home Assistant

Home Assistant has no own integration; the community uses AlphaESS' cloud or these registers. Reading only.
