# Meteorologisk institutt (Yr)

Weather and an hourly forecast for the whole world from the Norwegian Meteorological Institute, the source behind Yr.

**In Home Assistant:** [Meteorologisk institutt (Met.no)](https://www.home-assistant.io/integrations/met/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to do. The place comes from your home in the settings.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Meteorologisk institutt (Yr)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outdoor temperature** (°C)
- **Weather**
- **Humidity** (%)
- **Wind speed** (m/s)
- **Air pressure** (hPa)
- **Clouds** (%)
- **Temperature forecast** (°C). It also holds the hours to come.
- **Rain forecast** (mm). It also holds the hours to come.

This integration only reads. Nothing can be changed with it.

## Examples

Roll in the awning when it blows, or leave out the watering when it rains.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Roll in the awning

- **When** *Wind speed* is above 10 m/s
- **Then** close the awning

### Watch out for frost

- **When** *Outdoor temperature* is below 2 °C
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service as Home Assistant's *Meteorologisk institutt (Met.no)* integration, which is its standard weather. Data from MET Norway, under the licence CC BY 4.0. Asked twice an hour.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Meteorologisk institutt (Yr)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
