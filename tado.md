**In Home Assistant:** [Tado](https://www.home-assistant.io/integrations/tado/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

After installing, the integration shows an address and a code. Open the address, sign in to tado and approve. That is done once.

tado allows only about a hundred questions a day without its subscription, so the rooms are read every quarter of an hour. With the subscription (Auto-Assist) you can read more often.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)
- **Heating** (%)

**Binary sensors**

- **Open window**: on when open
- **In contact**: on while connected

**Numbers**

- **Set temperature**: 5 to 25 °C

**Selects**

- **Mode**: Schedule, On, Off
- **Home or away**: Home, Away

## Differences from Home Assistant

The same rooms and controls as Home Assistant's *tado*, for tado X as well, which Home Assistant leaves to Matter. Not here: phones that are at home, the offset of a thermostat, and tado's own meter readings.
