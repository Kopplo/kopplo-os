# V2C Trydan

**In Home Assistant:** [V2C](https://www.home-assistant.io/integrations/v2c/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Charging power (W), Energy this time (kWh), Charging time (s), Power to the house (W), Solar power (W), Battery power (W).

**You can change:** Charging current (6 to 32 A), Lowest current (6 to 32 A), Highest current (6 to 32 A), Pause (on and off), Lock (on and off), Follow the timer (on and off), Follow the house (on and off), Pause following the house (on and off).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The charger has to be on the home network. Nothing to turn on.

## Compared with Home Assistant

Home Assistant's *V2C* integration uses the same addresses. The brightness of the lamps and the mode of the phases are left out.
