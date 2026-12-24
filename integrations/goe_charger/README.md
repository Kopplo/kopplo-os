# go-e Charger

**In Home Assistant:** [ha-goecharger-api2](https://github.com/marq24/ha-goecharger-api2), from the community  
**Compared with:** version 2026.11.3 (`f62d723`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Charger status, Charging power (W), Energy this time (kWh), Energy in total (kWh), Charging current, phase 1 to 3 (A), Allowed to charge.

**You can change:** Charging mode (Automatic, Stopped, Charge), Current limit (6 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Switch on *Local HTTP API v2* in the go-e app, under Internet, Advanced settings.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *go-eCharger API2* uses the same interface and has nearly every setting of the charger. This one has what automations need. *Current limit* is the number an automation sets to follow the solar power or a cheap price.
