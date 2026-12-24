# Cheapest hours

Shows when the cheapest hours of the day or the night are, from any price integration, for a car, a water heater or a pool pump.

**In Home Assistant:** no counterpart  
**Tried on a real device:** yes  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

First add an integration with electricity prices. The quickest way to this add-on is **Automations**, **New automation**, **In the cheapest hours**: the hub then adds it by itself.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Cheapest hours** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Price to follow**: A value of another integration, chosen from a list.
- **Length in hours**: From 1 to 20, 3 from the start.
- **Not before this hour of the day (0 to 23)**: From 0 to 23, 0 from the start.
- **Ready at this hour (0 to 23). The same as above means any time of the day**: From 0 to 23, 0 from the start.
- **The hours may be apart from each other**: Off from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Cheapest period starts**

### Binary sensors

- **Cheapest period now**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

In Home Assistant this is made with a template, a blueprint or a community integration. The add-on shows whether one of the cheapest hours is now and when the next begins, and an automation can start on it.

The hours are chosen between *Not before* and *Ready at*. With 18 and 7 they are chosen in the night, over midnight. With the same hour twice any time of the day will do. The cheapest hours are in one piece, unless you allow them to be apart from each other. When the prices for tomorrow come late, what has run already counts, so nothing runs longer than you asked for.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Cheapest hours** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
