# ABB Terra AC

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Current, phase 1 to 3 (A), Voltage, phase 1 to 3 (V), Charging power (W), Energy this time (kWh), Current without contact (A).

**You can change:** Highest current (0 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In ABB's TerraConfig app: turn on Modbus TCP (or RTU with an adapter) and set the charger as controlled by a local controller.

## Compared with Home Assistant

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. Without contact the charger goes back to its own fallback current, so the hub repeats the order every 30 seconds.
