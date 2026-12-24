# openSenseMap

A measuring station at openSenseMap, your own or a neighbour's: temperature, humidity, particles, light and whatever else it measures.

**In Home Assistant:** [openSenseMap](https://www.home-assistant.io/integrations/opensensemap/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Find the station at opensensemap.org and copy the address of its page.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **openSenseMap** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Station number, from the address of its page**
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **PM2.5** (µg/m³)
- **Luftdruck** (hPa)
- **Humidity** (%)
- **Measured**

This integration only reads. Nothing can be changed with it.

## Examples

Prepare the heating for the cold, or air when the air outside is good.

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant shows a fixed list of kinds. Here everything the station measures is shown, up to 30 values.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **openSenseMap** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
