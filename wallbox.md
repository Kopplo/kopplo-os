**In Home Assistant:** [Wallbox](https://www.home-assistant.io/integrations/wallbox/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** Internet, read now and then

## Prerequisites

Use the e-mail and password of the myWallbox app. Wallbox stops accounts that ask too often, so the hub reads every 90 seconds. Chargers with OCPP can use the integration *OCPP charger* instead, without the cloud.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Charging power** (W)
- **Energy this time** (kWh)
- **Solar energy this time** (kWh)
- **Charging time** (s)

**Switches**

- **Lock**
- **Charge**

**Numbers**

- **Highest current**: 6 to 32 A

## Differences from Home Assistant

Home Assistant's *Wallbox* integration uses the same service. The price, the solar mode (Eco-Smart) and the timetable are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands.
