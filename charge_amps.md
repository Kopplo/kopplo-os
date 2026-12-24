**In Home Assistant:** [hass-chargeamps](https://github.com/kirei/hass-chargeamps), from the community  
**Compared with:** version 2.5.0 (`6c549cf`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** Internet, read now and then

## Prerequisites

You need an account in the Charge Amps app and an API key, which Charge Amps' support gives to owners who ask for one. The chargers that speak OCPP can use the integration *OCPP charger* instead, without the cloud.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Energy this time** (kWh)
- **Charging power** (W)

**Switches**

- **Lock the cable**

**Numbers**

- **Highest current**: 6 to 32 A

**Selects**

- **Mode**: On, Off, Schedule

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Charge Amps* uses the same service. Starting with a tag, restarting and the lamps of the charger are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands.
