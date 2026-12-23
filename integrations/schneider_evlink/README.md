# Schneider EVlink Pro

## Before you start

Turn on Modbus TCP in the charger's web page and choose that an energy management system may control it. Newer firmware is needed.

## Compared with Home Assistant

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. Without a life sign the charger goes back to its fallback current; the hub therefore repeats the order every 15 seconds. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
