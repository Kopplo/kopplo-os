# Buienradar

The weather now at the nearest Dutch weather station, from Buienradar: temperature, wind, rain, sun and visibility.

**In Home Assistant:** [Buienradar](https://www.home-assistant.io/integrations/buienradar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Nothing is needed. The nearest station with a temperature is used.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Buienradar** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Station**
- **Temperature** (°C)
- **Feels like** (°C)
- **Temperature at the ground** (°C)
- **Humidity** (%)
- **Wind** (m/s)
- **Wind force** (Beaufort)
- **Gusts** (m/s)
- **Wind direction** (°)
- **Air pressure** (hPa)
- **Visibility** (km)
- **Sunshine** (W/m²)
- **Rain, last hour** (mm)
- **Rain, 24 hours** (mm)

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

Home Assistant's *Buienradar* also shows the radar picture, the rain in the coming hours and the forecast for five days. For a forecast there is *Open-Meteo*.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Buienradar** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
