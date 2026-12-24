# evcc

**In Home Assistant:** [ha-evcc](https://github.com/marq24/ha-evcc), from the community  
**Compared with:** version 2026.12.5 (`3a17eea`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Power from the grid (W), Power to the house (W), Power from the battery (W), Battery (%), Electricity price (SEK/kWh), Car connected, Charging, Charging power (W), Energy this time (kWh), Car, Battery of the car (%), Range (km).

**You can change:** Mode (Off, Solar only, Least and solar, Fast), Charge to (0 to 100 %), Lowest current (6 to 32 A), Highest current (6 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

evcc runs on another computer at home. Write its address; the port is 7070 when you leave it out. A password in evcc protects its settings, not these values.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *evcc intg* uses the same interface and has many more settings.
