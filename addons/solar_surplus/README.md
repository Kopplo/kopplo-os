# Spare sun

Shows when your panels make more than the home uses, long enough to start something with it: a water heater, a car, a pool pump.

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

First add the integration of your inverter or your meter: the add-on needs to know the power from the grid. The quickest way is **Automations**, **New automation**, **With spare sun**: the hub then adds it by itself.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Spare sun** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Power from the grid**: A value of another integration, chosen from a list.
- **Plus means**: One of: Buying, Selling. `Buying` from the start.
- **What the device needs, in W**: From 50 to 22000, 2000 from the start.
- **Start and stop when it has been so for so many minutes**: From 0 to 60, 5 from the start.
- **Shortest time on, in minutes**: From 0 to 240, 15 from the start.
- **Power of a home battery, if you have one**: A value of another integration, chosen from a list. Can be left empty.
- **For the battery plus means**: One of: Discharging, Charging. `Discharging` from the start.
- **Level of the battery**: A value of another integration, chosen from a list. Can be left empty.
- **The battery comes first up to this level, in %**: From 0 to 100, 80 from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Sun to spare** (W)

### Binary sensors

- **Enough sun to spare**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

In Home Assistant this is made with templates, a blueprint or a community integration. The add-on shows how much is left over right now, and whether that has been enough for long enough to start something.

It starts when what you sell has been as much as the device needs for some minutes. It stops when a tenth of that has to be bought for as long, but not before the shortest time on. With a home battery, what goes into the battery counts as spare only above the level you choose, and what comes out of it never does. When the value of the grid is gone for five minutes, it says no.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Spare sun** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
