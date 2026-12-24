# Thermostat

Keeps a room at the temperature you want, with any temperature sensor and any switch, such as a plug with a heater.

**In Home Assistant:** [Generic Thermostat](https://www.home-assistant.io/integrations/generic_thermostat/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** On the hub, worked out there

## Prerequisites

You need a temperature and something to turn on and off. A heater of more than 2 kW needs a relay made for it, and a heater must have its own protection against overheating: this add-on is a comfort, not a safety device. For one more room, press **Add another** on its card.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Thermostat** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Temperature to follow**: A value of another integration, chosen from a list.
- **What to turn on and off**: A value of another integration, chosen from a list.
- **What it does**: One of: Heats, Cools. `Heats` from the start.
- **Allowed difference in degrees**: From 0.1 to 3, 0.3 from the start.
- **Shortest time on or off, in minutes**: From 0 to 60, 5 from the start.
- **Temperature when away**: From 5 to 30, 16 from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Temperature now** (°C)

### Binary sensors

- **Heating**: on while it runs

### Switches

- **Thermostat on**
- **Away**

### Numbers

- **Wanted temperature**: 5 to 35 °C

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

The same way of working: wanted temperature, allowed difference, shortest time on or off, away. When the sensor is silent for ten minutes the heater is turned off, which Home Assistant does not do by itself. Presets other than away, and heating and cooling at once, are left out.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Thermostat** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
