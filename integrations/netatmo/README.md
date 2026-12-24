# Netatmo weather station

Netatmo weather stations and indoor air monitors: temperature, humidity, carbon dioxide, noise, rain and wind.

**In Home Assistant:** [Netatmo](https://www.home-assistant.io/integrations/netatmo/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at dev.netatmo.com, choose *My apps* and *Create*.
2. Copy the client ID and the client secret.
3. On the same page, under *Token generator*, choose *read_station* and *read_homecoach*, press *Generate token*, and copy the **refresh token**.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Netatmo weather station** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Client ID**
- **Client secret**: Kept on the hub only, and never shown again.
- **Refresh token**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 180 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)
- **Carbon dioxide** (ppm)
- **Noise** (dB)
- **Air pressure** (hPa)
- **Battery** (%)
- **Wind** (km/h)
- **Gusts** (km/h)
- **Wind direction** (°)
- **Rain now** (mm)
- **Rain, last hour** (mm)
- **Rain today** (mm)

This integration only reads. Nothing can be changed with it.

## Examples

Roll in the awning when it blows, or leave out the watering when it rains.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Roll in the awning

- **When** *Wind* is above 10 m/s
- **Then** close the awning

### Watch out for frost

- **When** *Temperature* is below 2 °C
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Netatmo* also has the brand's thermostats, valves, cameras, blinds and the public weather map. Here only the weather stations and air monitors.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Client secret* and *Refresh token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Netatmo weather station** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
