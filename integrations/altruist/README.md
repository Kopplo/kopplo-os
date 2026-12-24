# Altruist sensor

The Altruist air sensor from Robonomics: dust, temperature, humidity, pressure, noise and carbon dioxide.

**In Home Assistant:** [Altruist](https://www.home-assistant.io/integrations/altruist/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** At home, read now and then

## Supported devices

The Altruist air sensor from Robonomics.

## Prerequisites

The sensor must be on the home network. It keeps sending to its own service as well.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Altruist sensor** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the sensor**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Wi-Fi** (dBm)
- **Dust, PM10** (µg/m³)
- **Fine dust, PM2.5** (µg/m³)
- **Humidity** (%)
- **Temperature** (°C)
- **Pressure** (hPa)
- **Noise, highest** (dB)
- **Noise** (dB)
- **Radiation** (µR/h)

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

The same values.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Altruist sensor** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
