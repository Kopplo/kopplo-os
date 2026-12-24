# OpenWeather

OpenWeather: the weather now and the quality of the air, anywhere in the world.

**In Home Assistant:** [OpenWeatherMap](https://www.home-assistant.io/integrations/openweathermap/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at openweathermap.org. A new key can take an hour or two before it works.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **OpenWeather** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Read every (seconds)**: How often the values are read. From 120 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Feels like** (°C)
- **Humidity** (%)
- **Air pressure** (hPa)
- **Wind** (m/s)
- **Gusts** (m/s)
- **Wind direction** (°)
- **Clouds** (%)
- **Visibility** (km)
- **Weather**
- **Rain, last hour** (mm)
- **Snow, last hour** (mm)
- **Quality of the air**
- **Particles PM2.5** (µg/m³)
- **Particles PM10** (µg/m³)
- **Ozone** (µg/m³)
- **Nitrogen dioxide** (µg/m³)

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

The hub asks the service for new values every 600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *OpenWeatherMap* can also use the paid plan with forecasts for hours and days. Without a key, *Open-Meteo* gives the weather and the forecast.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **OpenWeather** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
