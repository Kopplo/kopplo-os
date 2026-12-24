# Power peaks of the month

Follows the hours with the highest use this month, for a grid fee that depends on them.

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

Choose the power that the whole home takes from the grid. How many peaks count, and at which hours, stands in the price list of your grid company.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Power peaks of the month** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Power of the whole home**: A value of another integration, chosen from a list.
- **Its unit**: The number of the device on Modbus. Change it only when the device has another one. One of: W, kW. `W` from the start.
- **How many peaks are averaged**: From 1 to 10, 3 from the start.
- **At most one peak a day**: On from the start.
- **Counted from this hour**: From 0 to 23, 0 from the start.
- **Counted until this hour**: From 1 to 24, 24 from the start.
- **Only Monday to Friday**: Off from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Mean of the peaks** (kW)
- **Highest hour** (kW)
- **This hour so far** (kW)
- **Left before a new peak** (kW)
- **Last month** (kW)

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

Home Assistant has nothing built in for this; people use a community integration or templates. *Left before a new peak* suits an automation that turns something off.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Power peaks of the month** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
