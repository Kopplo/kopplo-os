# cFos Power Brain

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet

## What you get

**You can read:** Energy in total (kWh), Charging power (W), Current, phase 1 to 3 (A), Status.

**You can change:** Charging current (6 to 32 A), Charging allowed (on and off).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on the Modbus server in the wallbox under *Configuration*; it uses port 4701.

## Compared with Home Assistant

Home Assistant has no own integration; the community has one for the wallbox's web interface.
