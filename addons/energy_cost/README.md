# Cost of energy

Works out what the electricity of a device or the whole home costs, from its meter and the price at that time.

**In Home Assistant:** [Energy](https://www.home-assistant.io/integrations/energy/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

First add an integration with electricity prices, and one with a meter in kWh. If the price is without taxes and grid fees, write those as fees per kWh.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Cost of energy** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Energy meter in kWh**: A value of another integration, chosen from a list.
- **Price per kWh**: A value of another integration, chosen from a list.
- **Fees per kWh on top, in the same money**: From 0 to 10, 0 from the start.
- **Money**: `kr` from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Today** (kr)
- **Yesterday** (kr)
- **This month** (kr)
- **Last month** (kr)
- **Since it was added** (kr)
- **Mean price this month** (kr/kWh)

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

Home Assistant works this out inside its Energy page. Here it is a value like any other, which can be shown, recorded and used in automations. Fixed fees per month are not counted.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Cost of energy** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
