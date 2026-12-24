# Charge Amps

**In Home Assistant:** [hass-chargeamps](https://github.com/kirei/hass-chargeamps), from the community  
**Tried on a real device:** not yet

## Before you start

You need an account in the Charge Amps app and an API key, which Charge Amps' support gives to owners who ask for one. The chargers that speak OCPP can use the integration *OCPP charger* instead, without the cloud.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Charge Amps* uses the same service. Starting with a tag, restarting and the lamps of the charger are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands.
