# Nord Pool

Electricity spot prices from Nord Pool for today and tomorrow, per quarter of an hour, for the Nordics, the Baltics and much of Europe. Excluding VAT, taxes and grid fees.

**In Home Assistant:** [Nord Pool](https://www.home-assistant.io/integrations/nordpool/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

Only choose the price area.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Nord Pool** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Price area**: One of: SE1, SE2, SE3, SE4, NO1, NO2, NO3, NO4, NO5, DK1, DK2, FI, EE, LV, LT and more.
- **Currency**: One of: SEK, NOK, DKK, EUR, PLN, BGN, RON. `SEK` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Electricity price** (SEK/kWh). It also holds the hours to come.

This integration only reads. Nothing can be changed with it.

## Examples

Run the heat pump, the car charger or the dishwasher in the cheapest hours. The add-on *Cheapest hours* picks them.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run things in the cheap hours

- **When** *Electricity price* is among the cheapest hours of the day
- **Then** turn on the water heater, the car charger or the dishwasher
- **Afterwards** turn it off

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Nord Pool* integration uses the same source. This one has one price area and gives the same prices, without its lowest, highest and block prices: the add-on *Cheapest hours* and your automations find those from the series. Nord Pool allows private use of the data.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Nord Pool** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
