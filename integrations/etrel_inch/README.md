# Etrel INCH and sonnenCharger

## Before you start

Turn on Modbus TCP and *power management by an external system* in the charger's web page.

## Compared with Home Assistant

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
