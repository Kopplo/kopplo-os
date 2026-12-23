# Webasto Unite and Vestel EVC04

## Before you start

Turn on Modbus TCP in the charger's web page, under *Local load management*, and choose *Modbus TCP* with the role *Slave*.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration for the Webasto Unite reads the same registers. A charger that speaks OCPP can use the integration *OCPP charger* instead. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. Without contact the charger goes back to its own failsafe current; the hub therefore repeats the order and the life sign every 15 seconds. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
