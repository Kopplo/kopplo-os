**In Home Assistant:** [Airthings](https://www.home-assistant.io/integrations/airthings/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** Internet, read now and then

## Prerequisites

1. The devices must reach Airthings' cloud: through a SmartLink hub, a View with Wi-Fi, or a Renew.
2. Make an API client at consumer-api-doc.airthings.com and copy its client ID and secret.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Radon** (Bq/m³)
- **Carbon dioxide** (ppm)
- **Temperature** (°C)
- **Battery** (%)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same cloud service as Home Assistant's *Airthings* integration. Home Assistant can also read some Airthings devices straight over Bluetooth, with *Airthings BLE*. That needs a connection to the device, and this hub only listens to Bluetooth.
