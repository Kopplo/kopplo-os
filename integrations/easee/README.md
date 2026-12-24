# Easee

**In Home Assistant:** [easee_hass](https://github.com/nordicopen/easee_hass), from the community  
**Compared with:** version 2026.11.0 (`293856d`)  
**Tried on a real device:** charger with Equalizer, in an earlier version of Kopplo OS

## What you get

**You can read:** Charger status, Charging power (W), Energy this time (kWh), Energy in total (kWh), Allowed current (A), What limits the charging, Charging current, phase 1 to 3 (A), Charger online, Power from the grid (minus: sold) (W), Bought from the grid in total (kWh), Sold to the grid in total (kWh), House current, phase 1 to 3 (A).

**You can change:** Charging allowed (on and off), Highest current (0 to 32 A), Smart charging (on and off), Cable always locked (on and off), Charger in use (on and off).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Use the e-mail or phone number and the password of the Easee app.
2. An Equalizer is found by itself.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Easee EV Charger* uses the same cloud service and has many more settings and diagnostic values. This one has what automations need: whether charging is allowed, the highest current, smart charging, the cable lock, and the current of the house from the Equalizer. Easee chargers can also speak OCPP: then the integration *OCPP charger* works without the cloud.
