# Phoenix Contact CHARX

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet

## What you get

**You can read:** Voltage, phase 1 to 3 (V), Current, phase 1 to 3 (A), Charging power (W), Energy in total (kWh), Energy this time (kWh), Status.

**You can change:** Charging allowed (on and off), Charging current (6 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus TCP in the controller's web page and set the release of the charging point to *Modbus*. A station with several outlets has one number for each.

## Compared with Home Assistant

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. The status is the letter of the standard: A no car, B connected, C charging, E and F fault.
