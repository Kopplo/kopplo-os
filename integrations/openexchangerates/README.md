# Open Exchange Rates

What a currency costs in others, from Open Exchange Rates.

**In Home Assistant:** [Open Exchange Rates](https://www.home-assistant.io/integrations/openexchangerates/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** Internet, read now and then

## Prerequisites

Make a free app ID at openexchangerates.org. It gives 1,000 questions a month: one an hour is 720.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Open Exchange Rates** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **App ID**: Kept on the hub only, and never shown again.
- **Your currency**: `SEK` from the start.
- **Currencies to show, with commas between**: `EUR, USD, NOK, DKK` from the start.
- **Read every (seconds)**: How often the values are read. From 3600 to 86400, 3600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **1 EUR costs** (SEK)
- **1 USD costs** (SEK)

This integration only reads. Nothing can be changed with it.

## Examples

Follow a currency in the history, and get a message when it is cheap.

## Data updates

The hub asks the service for new values every 3600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant shows how much of the other currency you get for one of yours. Here it is the other way round: what one euro or dollar costs. Free accounts work with every base currency.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *App ID* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Open Exchange Rates** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
