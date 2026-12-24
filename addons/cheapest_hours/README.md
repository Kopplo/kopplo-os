# Cheapest hours

Shows when the cheapest period of the day is, from any price integration.

**In Home Assistant:** no counterpart  
**Tried on a real device:** yes  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

First add an integration with electricity prices.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Cheapest hours** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Price to follow**: A value of another integration, chosen from a list.
- **Length in hours**: From 1 to 12, 3 from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Cheapest period starts**

### Binary sensors

- **Cheapest period now**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

In Home Assistant this is made with a template, a blueprint or a community integration. The add-on shows when the cheapest period of the length you choose begins and whether it is now, and an automation can start on it.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Cheapest hours** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
