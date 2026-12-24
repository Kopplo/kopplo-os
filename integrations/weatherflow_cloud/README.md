# WeatherFlow Tempest

Tempest weather stations from WeatherFlow: temperature, wind, rain, lightning, sun and air pressure.

**In Home Assistant:** [WeatherflowCloud](https://www.home-assistant.io/integrations/weatherflow_cloud/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Make a token at tempestwx.com under *Settings, Data Authorizations*. The number of the station is the last part of the address when you look at your station there.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **WeatherFlow Tempest** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Number of the station**
- **Token**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 60 from the start.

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
- **Rain, last hour** (mm)
- **Rain today** (mm)
- **Air pressure** (hPa)
- **Trend of the air pressure**
- **Sunshine** (W/m²)
- **UV index**
- **Light** (lx)
- **Lightning, last hour**
- **Distance of the last lightning** (km)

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

The hub asks the service for new values every 60 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *WeatherflowCloud* also has the forecast and gets wind and lightning the moment they come. Here everything comes once a minute. The forecast can be had from *Open-Meteo*.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **WeatherFlow Tempest** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
