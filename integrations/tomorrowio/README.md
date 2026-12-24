# Tomorrow.io

The weather now from Tomorrow.io: temperature, wind, rain, clouds and sight.

**In Home Assistant:** [Tomorrow.io](https://www.home-assistant.io/integrations/tomorrowio/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at tomorrow.io. It gives 25 questions an hour and 500 a day.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tomorrow.io** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Tomorrow.io key**: Kept on the hub only, and never shown again.
- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 900 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Feels like** (°C)
- **Dew point** (°C)
- **Humidity** (%)
- **Wind** (m/s)
- **Gusts** (m/s)
- **Wind direction** (°)
- **Rain** (mm/h)
- **Snow** (mm/h)
- **Chance of rain or snow** (%)
- **Clouds** (%)
- **Sight** (km)
- **UV index**
- **Pressure** (hPa)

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

The hub asks the service for new values every 900 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The weather now. The forecast, pollen, air quality and fire risk are left out; use **Open-Meteo** for a forecast without a key.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Tomorrow.io key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tomorrow.io** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
