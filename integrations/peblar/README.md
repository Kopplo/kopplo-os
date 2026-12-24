# Peblar

**In Home Assistant:** [Peblar](https://www.home-assistant.io/integrations/peblar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Energy in total (kWh), Power, phase 1 to 3 (W), Charging power (W), Voltage, phase 1 to 3 (V), Current, phase 1 to 3 (A), Status.

**You can change:** Highest current (0 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The charger needs firmware 1.6 or later. Turn on Modbus TCP in its web page, with permission to read and write.

## Compared with Home Assistant

Home Assistant's *Peblar Rocksolid EV Chargers* integration uses the charger's REST API; this one uses Modbus and has the same main values. Restarting the charger and its updates are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands.
