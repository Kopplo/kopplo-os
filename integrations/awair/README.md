# Awair

Awair Element, Omni, Mint, Glow C and 2nd Edition: score, carbon dioxide, VOC, particles, temperature and humidity, directly from the sensor.

**In Home Assistant:** [Awair](https://www.home-assistant.io/integrations/awair/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

Awair Element, Omni, Mint, Glow C and 2nd Edition.

## Prerequisites

In the Awair app: the device, *Awair+*, *Awair APIs*, and turn on *Local API*.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Awair** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Awair**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Awair score** (%)
- **Temperature** (°C)
- **Humidity** (%)
- **Carbon dioxide** (ppm)
- **VOC** (ppb)
- **Particles PM2.5** (µg/m³)
- **Particles PM10, estimated** (µg/m³)
- **Dew point** (°C)

This integration only reads. Nothing can be changed with it.

## Examples

Start the ventilation when the air gets bad, or get a message about it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Fresh air when it is needed

- **When** *Carbon dioxide* is above 1,000 ppm for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 800 ppm

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Awair* can also ask Awair's cloud, which older models without the local interface need. Here only the local one is used.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Awair** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
