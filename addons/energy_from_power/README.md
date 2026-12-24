# Energy from power

Works out kWh from a value in watts, for a device that only shows its power.

**In Home Assistant:** [Integral](https://www.home-assistant.io/integrations/integration/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

Choose a value in W or kW that is read often. The result is an estimate: the more often the power is read, the better. If the device has a meter of its own, use that.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Energy from power** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Power to follow**: A value of another integration, chosen from a list.
- **Its unit**: The number of the device on Modbus. Change it only when the device has another one. One of: W, kW. `W` from the start.
- **What to count**: One of: All, Only above zero, Only below zero. `Only above zero` from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Today** (kWh)

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

The same as Home Assistant's *Integral* with the trapezoidal way and kWh. Other units and ways are left out.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Energy from power** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
