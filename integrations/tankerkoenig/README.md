# Tankerkönig (fuel prices in Germany)

The prices of diesel, E5 and E10 at the petrol stations around you in Germany, and which is cheapest now.

**In Home Assistant:** [Tankerkoenig](https://www.home-assistant.io/integrations/tankerkoenig/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Cars and fuel  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at creativecommons.tankerkoenig.de. The service asks everybody to look no more often than every five minutes.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tankerkönig (fuel prices in Germany)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Within (km)**: From 1 to 25, 5 from the start.
- **Show how many stations**: From 1 to 10, 5 from the start.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 900 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **E5, cheapest** (EUR/L)
- **E5, where**
- **E10, cheapest** (EUR/L)
- **E10, where**
- **Diesel, cheapest** (EUR/L)
- **Diesel, where**
- **E5** (EUR/L)
- **E10** (EUR/L)
- **Diesel** (EUR/L)
- **Distance** (km)

### Binary sensors

- **Open**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when the price is right, or when something is due.

## Data updates

The hub asks the service for new values every 900 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service as Home Assistant's *Tankerkoenig*. That one follows the stations you choose; here the nearest are shown, and the cheapest of all within the distance.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tankerkönig (fuel prices in Germany)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
