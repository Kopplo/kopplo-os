**In Home Assistant:** [Ecowitt](https://www.home-assistant.io/integrations/ecowitt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** At home, read now and then

## Supported devices

Weather stations with an Ecowitt gateway or display (GW1100, GW2000, GW3000, HP2560 and others), also Froggit and Waldbeck.

## Prerequisites

Give the gateway a fixed address in the router. Nothing has to be set on it, and its own app goes on working. Units do not matter: the hub changes them to metric.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)
- **Feels like** (°C)
- **Dew point** (°C)
- **Wind** (m/s)
- **Gusts** (m/s)
- **Sunshine** (W/m²)
- **UV index**
- **Wind direction** (°)
- **Rain now** (mm/h)
- **Rain today** (mm)
- **Temperature inside** (°C)
- **Humidity inside** (%)
- **Air pressure** (hPa)
- **Lightning today**
- **Distance of the last lightning** (km)
- **Soil moisture** (%)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Ecowitt* waits for the gateway to call and needs an address and a path written on the gateway. This one asks the gateway itself, which newer models can answer. Older consoles without their own page can use the integration *Webhook*. Batteries of the sensors are left out.
