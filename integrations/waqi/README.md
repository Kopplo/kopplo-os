# World Air Quality Index

The quality of the air outside, from the official measuring station nearest to you, in more than 100 countries.

**In Home Assistant:** [World Air Quality Index (WAQI)](https://www.home-assistant.io/integrations/waqi/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Ask for a free token at aqicn.org/data-platform/token. To use another station, search for it at aqicn.org and write its number with an @.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **World Air Quality Index** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Token**: Kept on the hub only, and never shown again.
- **Another station, such as @4584**: Can be left empty.
- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 900 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Air quality index**
- **Quality of the air**
- **Station**
- **Index of PM2.5**
- **Index of PM10**
- **Index of ozone**
- **Index of nitrogen dioxide**
- **Index of sulphur dioxide**
- **Index of carbon monoxide**
- **Temperature** (°C)
- **Humidity** (%)
- **Air pressure** (hPa)

This integration only reads. Nothing can be changed with it.

## Examples

Prepare the heating for the cold, or air when the air outside is good.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Watch out for frost

- **When** *Temperature* is below 2 °C
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 900 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service and values as Home Assistant's *World Air Quality Index*.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **World Air Quality Index** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
