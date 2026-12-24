# EnergyZero

The hourly electricity price in the Netherlands, today and tomorrow, from EnergyZero. Used by many Dutch suppliers.

**In Home Assistant:** [EnergyZero](https://www.home-assistant.io/integrations/energyzero/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to sign up for. Write what your supplier and the energy tax add to each kWh, without VAT, and the price is what you pay.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **EnergyZero** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Add to every kWh (EUR)**: From 0 to 1, 0 from the start.
- **VAT (%)**: From 0 to 30, 21 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Electricity price** (EUR/kWh). It also holds the hours to come.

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

The same service as Home Assistant's *EnergyZero*, without the gas price. Automations can use the price now and the prices ahead, for example *when the price is among the lowest four hours*.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **EnergyZero** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
