**In Home Assistant:** [OpenWeatherMap](https://www.home-assistant.io/integrations/openweathermap/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at openweathermap.org. A new key can take an hour or two before it works.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Feels like** (°C)
- **Humidity** (%)
- **Air pressure** (hPa)
- **Wind** (m/s)
- **Gusts** (m/s)
- **Wind direction** (°)
- **Clouds** (%)
- **Visibility** (km)
- **Weather**
- **Rain, last hour** (mm)
- **Snow, last hour** (mm)
- **Quality of the air**
- **Particles PM2.5** (µg/m³)
- **Particles PM10** (µg/m³)
- **Ozone** (µg/m³)
- **Nitrogen dioxide** (µg/m³)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *OpenWeatherMap* can also use the paid plan with forecasts for hours and days. Without a key, *Open-Meteo* gives the weather and the forecast.
