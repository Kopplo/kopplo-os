# Charge Amps

**In Home Assistant:** [hass-chargeamps](https://github.com/kirei/hass-chargeamps), from the community  
**Compared with:** version 2.5.0 (`6c549cf`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Energy this time (kWh), Charging power (W).

**You can change:** Mode (On, Off, Schedule), Highest current (6 to 32 A), Lock the cable (on and off).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need an account in the Charge Amps app and an API key, which Charge Amps' support gives to owners who ask for one. The chargers that speak OCPP can use the integration *OCPP charger* instead, without the cloud.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Charge Amps* uses the same service. Starting with a tag, restarting and the lamps of the charger are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands.
