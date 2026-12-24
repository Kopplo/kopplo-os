# Wallbox

**In Home Assistant:** [Wallbox](https://www.home-assistant.io/integrations/wallbox/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Charging power (W), Energy this time (kWh), Solar energy this time (kWh), Charging time (s).

**You can change:** Highest current (6 to 32 A), Lock (on and off), Charge (on and off).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Use the e-mail and password of the myWallbox app. Wallbox stops accounts that ask too often, so the hub reads every 90 seconds. Chargers with OCPP can use the integration *OCPP charger* instead, without the cloud.

## Compared with Home Assistant

Home Assistant's *Wallbox* integration uses the same service. The price, the solar mode (Eco-Smart) and the timetable are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands.
