**In Home Assistant:** [Nettigo Air Monitor](https://www.home-assistant.io/integrations/nam/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** At home, read now and then

## Supported devices

Air sensors built from the Nettigo or Sensor.Community (Airrohr) kits, on your own network.

## Prerequisites

The hub can find a Nettigo Air Monitor by itself. For an Airrohr, look up its address in the router. A user name is only needed when you have set one.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Particles PM10 (SDS)** (µg/m³)
- **Particles PM2.5 (SDS)** (µg/m³)
- **Temperature (BME280)** (°C)
- **Humidity (BME280)** (%)
- **Air pressure (BME280)** (hPa)
- **Signal** (dBm)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Nettigo Air Monitor* shows the same, and also the index CAQI, the uptime and an update button.
