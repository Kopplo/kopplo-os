# Ferroamp EnergyHub

**In Home Assistant:** [ha-ferroamp](https://github.com/henricm/ha-ferroamp), from the community  
**Compared with:** version 1.19.0 (`a405021`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Voltage, phase 1 to 3 (V), Energy sold (kWh), Energy bought (kWh), Power from the grid (W), Current from the grid, phase 1 to 3 (A), Solar energy in total (kWh), Solar power (W), Battery (%), Charged in total (kWh), Discharged in total (kWh), Power from the battery (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Modbus TCP has to be turned on in the EnergyHub: ask Ferroamp's support or your installer.

## Compared with Home Assistant

Home Assistant has no own integration; the community's *Ferroamp* uses the MQTT interface (ExtApi), which needs its own login and can also steer the battery. Reading only here.
