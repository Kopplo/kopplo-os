# NINA

Official warnings for a district in Germany from the NINA app of the civil protection office: storms, floods, fires and other dangers.

**In Home Assistant:** [NINA](https://www.home-assistant.io/integrations/nina/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Look up the regional key (Regionalschlüssel, ARS) of your district, for example 091620000000 for Munich. The first five digits are enough.

This is a help, not a replacement for the app or for sirens: a warning can come some minutes late, and never when your internet is down.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **NINA** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Regional key of the district, twelve digits**
- **Leave out warnings with this word in the title**: Can be left empty.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Warnings**
- **Severity**
- **Most serious warning**
- **Sent by**

### Binary sensors

- **Warning**: on when it is not safe

This integration only reads. Nothing can be changed with it.

## Examples

Roll in the awning when it blows, or leave out the watering when it rains.

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant makes several places for warnings, with description and advice. Here the most serious one is shown, with the number of warnings. The filter by area is left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **NINA** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
