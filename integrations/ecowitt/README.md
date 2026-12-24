# Ecowitt

**In Home Assistant:** [Ecowitt](https://www.home-assistant.io/integrations/ecowitt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Humidity (%), Feels like (°C), Dew point (°C), Wind (m/s), Gusts (m/s), Sunshine (W/m²), UV index, Wind direction (°), Rain now (mm/h), Rain today (mm), Temperature inside (°C), Humidity inside (%), Air pressure (hPa), Lightning today, Distance of the last lightning (km), Soil moisture (%).

It only reads; nothing can be changed.

**An idea:** Roll in the awning when it blows, or leave out the watering when it rains.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Give the gateway a fixed address in the router. Nothing has to be set on it, and its own app goes on working. Units do not matter: the hub changes them to metric.

## Compared with Home Assistant

Home Assistant's *Ecowitt* waits for the gateway to call and needs an address and a path written on the gateway. This one asks the gateway itself, which newer models can answer. Older consoles without their own page can use the integration *Webhook*. Batteries of the sensors are left out.
