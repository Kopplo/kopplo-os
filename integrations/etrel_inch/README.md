# Etrel INCH and sonnenCharger

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet

## Before you start

Turn on Modbus TCP and *power management by an external system* in the charger's web page.

## Compared with Home Assistant

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands.
