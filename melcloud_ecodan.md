**In Home Assistant:** [MELCloud](https://www.home-assistant.io/integrations/melcloud/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** Ecodan air-to-water heat pump  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

1. Use the e-mail and the password of the MELCloud app. Accounts that have been moved to the new *MELCloud Home* app are not covered.
2. MELCloud blocks accounts that ask too often: leave the reading interval as it is.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Works on**
- **Outdoor temperature** (°C)
- **Supply line** (°C)
- **Return line** (°C)
- **Hot water** (°C)
- **Room 2** (°C)

**Switches**

- **Heat pump on**
- **Heat water now**

**Numbers**

- **Hot water, set to**: 40 to 60 °C
- **Supply line, set to**: 25 to 60 °C
- **Room 2, set to**: 10 to 30 °C

**Selects**

- **Heats by**: Room temperature, Fixed supply temperature, Weather curve

## Differences from Home Assistant

The same cloud service as Home Assistant's *MELCloud* integration, for air-to-water heat pumps (Ecodan) only: on and off, what the pump works on, hot water temperature and *Heat now*, room and flow temperature, and whether the room, the flow or the curve decides. Air-to-air units and the timers are left out. Changes reach the heat pump within a minute or two.
