# Twente Milieu

When the waste is collected in Twente in the Netherlands: the next day for each bin, and days left.

**In Home Assistant:** [Twente Milieu](https://www.home-assistant.io/integrations/twentemilieu/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Calendars and lists  
**Reached:** Internet, read now and then

## Prerequisites

Your address must be in the area of Twente Milieu.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Twente Milieu** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Post code**
- **House number**
- **House letter**: Can be left empty.
- **Read every (seconds)**: How often the values are read. From 3600 to 86400, 21600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Rest: days left** (d)
- **Rest: next day**
- **Paper: days left** (d)
- **Paper: next day**
- **Next bin**
- **Days to the next bin** (d)

### Binary sensors

- **Put out a bin tonight**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message the evening before the bin is collected.

## Data updates

The hub asks the service for new values every 21600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The next day for each bin. The calendar with all days is left out; days left and a reminder the evening before are extra.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Twente Milieu** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
