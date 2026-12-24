**In Home Assistant:** [WeatherflowCloud](https://www.home-assistant.io/integrations/weatherflow_cloud/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Make a token at tempestwx.com under *Settings, Data Authorizations*. The number of the station is the last part of the address when you look at your station there.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Feels like** (°C)
- **Dew point** (°C)
- **Humidity** (%)
- **Wind** (m/s)
- **Gusts** (m/s)
- **Wind direction** (°)
- **Rain, last hour** (mm)
- **Rain today** (mm)
- **Air pressure** (hPa)
- **Trend of the air pressure**
- **Sunshine** (W/m²)
- **UV index**
- **Light** (lx)
- **Lightning, last hour**
- **Distance of the last lightning** (km)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *WeatherflowCloud* also has the forecast and gets wind and lightning the moment they come. Here everything comes once a minute. The forecast can be had from *Open-Meteo*.
