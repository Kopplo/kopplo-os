**In Home Assistant:** [Ruuvi Gateway](https://www.home-assistant.io/integrations/ruuvi_gateway/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** At home, read now and then

## Supported devices

RuuviTag sensors through a Ruuvi Gateway.

## Prerequisites

On the gateway's own page: *Access settings*, allow reading from the home network and set a *Bearer token*. The hub finds the gateway by itself.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)
- **Air pressure** (hPa)
- **Battery voltage** (mV)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant passes on everything the gateway hears to its Bluetooth integrations. This one reads RuuviTags only.
