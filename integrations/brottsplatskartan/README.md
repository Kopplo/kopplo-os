# Brottsplatskartan

What the Swedish police have reported near your home or in your county: the newest event, and how many in the last day.

**In Home Assistant:** [Brottsplatskartan](https://www.home-assistant.io/integrations/brottsplatskartan/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Locks and alarms  
**Reached:** Internet, read now and then

## Prerequisites

Nothing is needed. Not everything the police do is published, and it can come hours later.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Brottsplatskartan** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Which events**: One of: Near the place below, Blekinge län, Dalarnas län, Gotlands län, Gävleborgs län, Hallands län, Jämtlands län, Jönköpings län, Kalmar län, Kronobergs län, Norrbottens län, Skåne län, Stockholms län, Södermanlands län, Uppsala län and more. `Near the place below` from the start.
- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Read every (seconds)**: How often the values are read. From 600 to 3600, 900 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Events in 24 hours**
- **Thefts and burglaries in 24 hours**
- **Newest event**
- **Newest event was in**
- **Newest event was reported**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when there has been a burglary near your home.

## Data updates

The hub asks the service for new values every 900 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant counts today's events by kind. Here the last 24 hours are counted, thefts and burglaries by themselves, and the newest event is shown. Only the first page of the list is read.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Brottsplatskartan** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
