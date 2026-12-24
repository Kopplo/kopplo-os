# OpenUV

The strength of the sun: UV index now and today's highest, the ozone layer, and how long your skin can take it.

**In Home Assistant:** [OpenUV](https://www.home-assistant.io/integrations/openuv/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at openuv.io. It allows 50 questions a day, which is enough for one an hour.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **OpenUV** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Skin type**: One of: 1 very fair, 2 fair, 3 medium, 4 olive, 5 brown, 6 dark. `2 fair` from the start.
- **Read every (seconds)**: How often the values are read. From 1800 to 3600, 3600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **UV index**
- **UV level**
- **Highest UV index today**
- **Ozone layer** (DU)
- **Time without protection** (min)

This integration only reads. Nothing can be changed with it.

## Examples

Prepare the heating for the cold, or air when the air outside is good.

## Data updates

The hub asks the service for new values every 3600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *OpenUV* shows the time without protection for all six skin types and when protection is needed. It asks only when an automation tells it to; here it is once an hour.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **OpenUV** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
