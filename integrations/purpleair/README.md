# PurpleAir

PurpleAir sensors on your own network: particles, air quality index, temperature, humidity and air pressure.

**In Home Assistant:** [PurpleAir](https://www.home-assistant.io/integrations/purpleair/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** At home, read now and then

## Supported devices

PurpleAir sensors on your own network.

## Prerequisites

The sensor must be on your own network. Give it a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **PurpleAir** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the sensor**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Particles PM1** (µg/m³)
- **Particles PM2.5** (µg/m³)
- **Particles PM10** (µg/m³)
- **Air quality index (US)**
- **Temperature** (°C)
- **Humidity** (%)
- **Dew point** (°C)
- **Air pressure** (hPa)
- **Signal** (dBm)

This integration only reads. Nothing can be changed with it.

## Examples

Prepare the heating for the cold, or air when the air outside is good.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Watch out for frost

- **When** *Temperature* is below 2 °C
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *PurpleAir* asks PurpleAir's paid service about any sensor in the world. This one asks your own sensor directly, for free. The sensor's own warmth makes its temperature a few degrees too high.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **PurpleAir** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
