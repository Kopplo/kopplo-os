**In Home Assistant:** [Trafikverket Weather Station](https://www.home-assistant.io/integrations/trafikverket_weatherstation/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at data.trafikverket.se. Find the name of the station near you on the map at trafikverket.se (*Trafikinformation, Väglag och väder*).

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)
- **Dew point** (°C)
- **Visibility** (m)
- **Wind** (m/s)
- **Wind direction** (°)
- **Gusts, last half hour** (m/s)
- **Falling now**
- **Rain and snow, last half hour** (mm)
- **Temperature of the road** (°C)

**Binary sensors**

- **Ice on the road**
- **Snow on the road**
- **Water on the road**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same values as Home Assistant's *Trafikverket Weather Station*. Some stations lack some of them.
