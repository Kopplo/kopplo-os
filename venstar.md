**In Home Assistant:** [Venstar](https://www.home-assistant.io/integrations/venstar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

Venstar ColorTouch and Explorer thermostats at home.

## Prerequisites

In the thermostat's menu, switch on **Wi-Fi, Local API**. Give the thermostat a fixed address in the router. A login set for the local interface is not supported yet, since the thermostat then wants an encrypted connection of its own; leave it off.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)
- **State**
- **Temperature outside** (°C)

**Binary sensors**

- **Fan running**: on while it runs
- **Change the air filter**: on when something is wrong

**Switches**

- **Fan always on**
- **Away**
- **Schedule**

**Numbers**

- **Heat to**: 1.7 to 37.2 °C
- **Cool to**: 1.7 to 37.2 °C

**Selects**

- **Mode**: Off, Heat, Cool, Automatic

## Differences from Home Assistant

The same as in Home Assistant for homes: temperatures, humidity, mode, fan, away, schedule, the outdoor sensor and the reminder for the filter. Hours of running per stage and the limits for drying and moistening are left out. Temperatures are shown in °C also when the thermostat uses °F.
