# OpenEVSE

**In Home Assistant:** [OpenEVSE](https://www.home-assistant.io/integrations/openevse/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Car connected, Charging current (A), Mains voltage (V), Energy this time (kWh), Energy in total (kWh), Temperature (°C), Charging power (W).

**You can change:** Highest current (6 to 48 A), Charging allowed (on and off).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The Wi-Fi module needs firmware 4 or later. Fill in the user name and password only when you have set them in the charger.

## Compared with Home Assistant

Home Assistant's *OpenEVSE* integration uses the same interface and has more values of the inner workings. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. What the hub sets counts as a manual change in the charger and stays until the car is unplugged or you clear it in the charger's page.
