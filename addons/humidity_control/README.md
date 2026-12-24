# Humidity control

Keeps the humidity of a room below or above what you want, with a fan, a dehumidifier or a humidifier on a switch.

**In Home Assistant:** [Generic hygrostat](https://www.home-assistant.io/integrations/generic_hygrostat/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** On the hub, worked out there

## Prerequisites

You need a humidity and something to turn on and off, such as a bathroom fan on a relay. For one more room, press **Add another** on its card.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Humidity control** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Humidity to follow**: A value of another integration, chosen from a list.
- **What to turn on and off**: A value of another integration, chosen from a list.
- **What it does**: One of: Dries, Humidifies. `Dries` from the start.
- **Allowed difference in percent**: From 1 to 20, 3 from the start.
- **Shortest time on or off, in minutes**: From 0 to 120, 10 from the start.
- **Longest time on, in minutes; 0 is without limit**: From 0 to 1440, 0 from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Humidity now** (%)

### Binary sensors

- **Drying**: on while it runs

### Switches

- **Control on**

### Numbers

- **Wanted humidity**: 20 to 90 %

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

The same way of working. The longest time on is extra, so that a fan does not run all summer; after it, the shortest time off counts before it starts again. Away is left out.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Humidity control** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
