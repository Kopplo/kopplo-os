# Tibber

Your own electricity price with tax and VAT, today and tomorrow in quarters, and what you used and paid yesterday.

**In Home Assistant:** [Tibber](https://www.home-assistant.io/integrations/tibber/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

Make an access token at developer.tibber.com.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tibber** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Access token, made at developer.tibber.com**: Kept on the hub only, and never shown again.
- **Which home, when you have more than one**: From 1 to 10, 1 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Price level**
- **Used yesterday** (kWh). It counts up, for the use of a day or a month.
- **Electricity price** (SEK/kWh). It also holds the hours to come.
- **Paid yesterday** (SEK)

This integration only reads. Nothing can be changed with it.

## Examples

Run the heat pump, the car charger or the dishwasher in the cheapest hours. The add-on *Cheapest hours* picks them.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run things in the cheap hours

- **When** *Price level* is among the cheapest hours of the day
- **Then** turn on the water heater, the car charger or the dishwasher
- **Afterwards** turn it off

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service as Home Assistant's *Tibber* integration: the price you pay with tax and VAT, today and tomorrow, and yesterday's use and cost. The live values of a Tibber Pulse are left out for now; read the meter with *P1 meter* or *HomeWizard* instead.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Access token, made at developer.tibber.com* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tibber** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
