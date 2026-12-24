# WeatherFlow Tempest

**In Home Assistant:** [WeatherflowCloud](https://www.home-assistant.io/integrations/weatherflow_cloud/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Feels like (°C), Dew point (°C), Humidity (%), Wind (m/s), Gusts (m/s), Wind direction (°), Rain, last hour (mm), Rain today (mm), Air pressure (hPa), Trend of the air pressure, Sunshine (W/m²), UV index, Light (lx), Lightning, last hour, Distance of the last lightning (km).

It only reads; nothing can be changed.

**An idea:** Roll in the awning when it blows, or leave out the watering when it rains.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Make a token at tempestwx.com under *Settings, Data Authorizations*. The number of the station is the last part of the address when you look at your station there.

## Compared with Home Assistant

Home Assistant's *WeatherflowCloud* also has the forecast and gets wind and lightning the moment they come. Here everything comes once a minute. The forecast can be had from *Open-Meteo*.
