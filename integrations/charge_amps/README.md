# Charge Amps

## Before you start

You need an account in the Charge Amps app and an API key, which Charge Amps' support gives to owners who ask for one. The chargers that speak OCPP can use the integration *OCPP charger* instead, without the cloud.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Charge Amps* uses the same service. Starting with a tag, restarting and the lamps of the charger are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
