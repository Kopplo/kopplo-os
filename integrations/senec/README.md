# SENEC.Home

**In Home Assistant:** [ha-senec-v3](https://github.com/marq24/ha-senec-v3), from the community  
**Compared with:** version 2026.12.0 (`6a6c549`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery (%), Battery power, plus is discharging (W), Power used at home (W), Solar power (W), Grid, plus is buying (W), Voltage of the battery (V), State, Temperature of the battery (°C).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Give the SENEC a fixed address in the router. Open that address in a browser: if a page with the power flow is shown, it works. The newest *Home.4* systems have no page and are not reached.

## Compared with Home Assistant

The *SENEC.Home* integration from the community reads several hundred values, and also through SENEC's web service. Here the ones you use every day.
