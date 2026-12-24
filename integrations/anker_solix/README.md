# Anker SOLIX

**In Home Assistant:** [ha-anker-solix](https://github.com/thomluther/ha-anker-solix), from the community  
**Compared with:** version 3.9.2.2 (`6cc67ec`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power, own panels (W), Solar power, other inverters (W), Power from the battery (W), Power from the grid (W), Battery (%), Solar energy in total (kWh), Charged in total (kWh), Discharged in total (kWh), Solar power (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus TCP for the battery in the Anker app.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Anker Solix* uses Anker's cloud and MQTT. This one asks the battery itself and reads only.
