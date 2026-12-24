# Ruuvi Gateway

**In Home Assistant:** [Ruuvi Gateway](https://www.home-assistant.io/integrations/ruuvi_gateway/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Humidity (%), Air pressure (hPa), Battery voltage (mV).

It only reads; nothing can be changed.

**An idea:** Prepare the heating for the cold, or air when the air outside is good.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

On the gateway's own page: *Access settings*, allow reading from the home network and set a *Bearer token*. The hub finds the gateway by itself.

## Compared with Home Assistant

Home Assistant passes on everything the gateway hears to its Bluetooth integrations. This one reads RuuviTags only.
