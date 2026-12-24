# Airthings

**In Home Assistant:** [Airthings](https://www.home-assistant.io/integrations/airthings/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Radon (Bq/m³), Carbon dioxide (ppm), Temperature (°C), Battery (%).

It only reads; nothing can be changed.

**An idea:** Start the ventilation when the air gets bad, or get a message about it.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. The devices must reach Airthings' cloud: through a SmartLink hub, a View with Wi-Fi, or a Renew.
2. Make an API client at consumer-api-doc.airthings.com and copy its client ID and secret.

## Compared with Home Assistant

The same cloud service as Home Assistant's *Airthings* integration. Home Assistant can also read some Airthings devices straight over Bluetooth, with *Airthings BLE*. That needs a connection to the device, and this hub only listens to Bluetooth.
