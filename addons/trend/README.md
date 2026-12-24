# Trend

Shows how fast a value rises or falls, such as degrees or kWh per hour.

**In Home Assistant:** [Derivative](https://www.home-assistant.io/integrations/derivative/), [Trend](https://www.home-assistant.io/integrations/trend/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Helpers  
**Reached:** On the hub, worked out there

## Prerequisites

Choose any value that is a number. The first answer comes after a few minutes. For one more value, press **Add another** on its card.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Trend** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Value to follow**: A value of another integration, chosen from a list.
- **Look back, in minutes**: From 5 to 240, 60 from the start.
- **Change per hour that counts as steady**: From 0 to 1000, 0.2 from the start.
- **Unit**: The number of the device on Modbus. Change it only when the device has another one. `°C` from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Change per hour** (°C/h)

### Binary sensors

- **Rising**
- **Falling**

### Texts

- **Direction**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

Home Assistant's *Derivative* and *Trend* in one, always per hour.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Trend** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
