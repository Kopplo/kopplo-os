# World Tides

High and low tide near your home: when the next ones come, and how high.

**In Home Assistant:** [World Tides](https://www.home-assistant.io/integrations/worldtidesinfo/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Water  
**Reached:** Internet, read now and then

## Prerequisites

Make a key at worldtides.info. New accounts get some free questions, and more cost a little; the hub asks four times a day.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **World Tides** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **WorldTides key**: Kept on the hub only, and never shown again.
- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Read every (seconds)**: How often the values are read. From 3600 to 86400, 21600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Next high tide**
- **Height at high tide** (m)
- **The water is**
- **Next low tide**
- **Height at low tide** (m)

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when it is time to go to the beach or to look after the boat.

## Data updates

The hub asks the service for new values every 21600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values. Whether the water rises or falls is extra.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *WorldTides key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **World Tides** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
