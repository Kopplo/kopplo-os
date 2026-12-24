# KEBA KeContact

**In Home Assistant:** [Keba Charging Station](https://www.home-assistant.io/integrations/keba/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Cable, Current, phase 1 to 3 (A), Charging power (W), Energy in total (kWh), Voltage, phase 1 to 3 (V), Energy this time (kWh).

**You can change:** Highest current (0 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus TCP: for the P30 with the switch DSW1.3 inside the charger, for the P40 in its settings page.

## Compared with Home Assistant

The integration *KEBA Charging Station* uses KEBA's UDP protocol. This one uses Modbus TCP and shows the same values. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. Starting with an RFID card and the text on the display are left out.
