**In Home Assistant:** [Airzone](https://www.home-assistant.io/integrations/airzone/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Airzone zoned heating and cooling on the home network.

## Prerequisites

Give the Airzone webserver a fixed address in the router. The local service answers at port 3000 and needs no password; older webservers may need an update from Airzone.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)

**Binary sensors**

- **Asks for air or heat**: on while it runs
- **Problem**: on when something is wrong

**Switches**

- **On**

**Numbers**

- **Set temperature**: 15 to 30 °C

**Selects**

- **Mode of the system**: Off, Fan, Cool, Heat, Dry

## Differences from Home Assistant

The same local service as Home Assistant's *Airzone*. Hot water, air quality and the grilles are not here.
