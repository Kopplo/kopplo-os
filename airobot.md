**In Home Assistant:** [Airobot](https://www.home-assistant.io/integrations/airobot/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Airobot smart thermostats for floor heating.

## Prerequisites

On the thermostat: *Settings, Mobile app, Connection to the local network*, switch on the local API. The device ID and the password are shown on the screen.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Air temperature** (°C)
- **Humidity** (%)
- **Hours of heating** (h)
- **Error code**

**Binary sensors**

- **Heating**: on when it is too hot
- **Open window**: on when open

**Switches**

- **Boost**
- **Child lock**

**Numbers**

- **Set temperature at home**: 5 to 35 °C
- **Set temperature when away**: 5 to 35 °C
- **Slack around the set temperature**: 0 to 0.5 °C

**Selects**

- **Home or away**: Home, Away

## Differences from Home Assistant

The same local service and controls as Home Assistant's *Airobot*.
