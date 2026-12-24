# Launch Library

The next rocket launch in the world: which rocket, from where, when and how sure it is.

**In Home Assistant:** [Launch Library](https://www.home-assistant.io/integrations/launch_library/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** Internet, read now and then

## Prerequisites

Nothing is needed. The service answers 15 questions an hour to those without an account.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Launch Library** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Read every (seconds)**: How often the values are read. From 900 to 86400, 3600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Next launch**
- **Time**
- **Hours left** (h)
- **Status**
- **Chance of good weather** (%)
- **Mission**
- **Company**
- **From**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message an hour before a launch.

## Data updates

The hub asks the service for new values every 3600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The next launch. Starship's own list is left out; hours left are extra.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Launch Library** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
