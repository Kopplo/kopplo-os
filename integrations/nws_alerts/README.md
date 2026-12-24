# Weather warnings, USA

Warnings from the National Weather Service for where you live: storm, flood, heat, snow and more.

**In Home Assistant:** [National Weather Service (NWS)](https://www.home-assistant.io/integrations/nws/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Nothing is needed. It works in the USA and its territories.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Weather warnings, USA** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Read every (seconds)**: How often the values are read. From 120 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Warnings now**
- **Severity**
- **Kind of warning**

### Binary sensors

- **Warning**: on when it is not safe

This integration only reads. Nothing can be changed with it.

## Examples

Roll in the awning when it blows, or leave out the watering when it rains.

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *National Weather Service* shows the weather and the forecast; warnings come from a community integration. For weather, use *Open-Meteo*.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Weather warnings, USA** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
