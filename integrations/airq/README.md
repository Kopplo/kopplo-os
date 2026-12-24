# air-Q

The air-Q air analyser: health and performance index, carbon dioxide, dust, vapours, temperature, humidity, noise and more.

**In Home Assistant:** [air-Q](https://www.home-assistant.io/integrations/airq/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** At home, read now and then

## Supported devices

The air-Q air analyser.

## Prerequisites

The password is the one you use in the air-Q app; from the start it is `airqsetup`.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **air-Q** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the air-Q**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Health index** (%)
- **Performance index** (%)
- **Carbon dioxide** (ppm)
- **Temperature** (°C)
- **Humidity** (%)
- **Water in the air** (g/m³)
- **Pressure** (hPa)
- **Vapours** (ppb)
- **Dust, PM1** (µg/m³)
- **Fine dust, PM2.5** (µg/m³)
- **Dust, PM10** (µg/m³)
- **Noise** (dB)
- **Status**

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

The same values from every sensor your model has. The lamps on the front are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **air-Q** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
