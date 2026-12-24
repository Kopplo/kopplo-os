# Fuel prices in Denmark

Petrol and diesel prices at chosen petrol stations in Denmark, from fuelprices.dk.

**In Home Assistant:** [Fuelprices.dk](https://www.home-assistant.io/integrations/fuelprices_dk/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Cars and fuel  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at fuelprices.dk, and look up the numbers of your petrol stations there.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Fuel prices in Denmark** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **Numbers of the stations, with commas between**
- **Read every (seconds)**: How often the values are read. From 900 to 3600, 3600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Blyfri95** (DKK/L)
- **Blyfri98** (DKK/L)
- **Diesel** (DKK/L)

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when the price is right, or when something is due.

## Data updates

The hub asks the service for new values every 3600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service as Home Assistant's *Fuelprices.dk*, where the stations are chosen from a list.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Fuel prices in Denmark** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
