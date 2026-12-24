# PEGELONLINE

Water in Germany's large rivers and on its coast: level, flow, speed and temperature at a measuring station.

**In Home Assistant:** [PEGELONLINE](https://www.home-assistant.io/integrations/pegel_online/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Water  
**Reached:** Internet, read now and then

## Prerequisites

Find the station at pegelonline.wsv.de and write its name as it is written there.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **PEGELONLINE** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Station, such as DRESDEN**
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **River**
- **Water level** (cm)
- **Water level is**
- **Compared with other years**
- **Measured**
- **Flow** (m³/s)

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when the river rises above a level you choose.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Water that never stops

- **When** *Flow* has been above 0 for an hour
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values. The station is written by name and not chosen on a map; whether the level is falling, and how it compares with other years, are extra.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **PEGELONLINE** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
