# eQ-3 MAX!

The heating system MAX! from eQ-3 through its Cube: radiator thermostats, wall thermostats and window contacts, room by room.

**In Home Assistant:** [eQ-3 MAX!](https://www.home-assistant.io/integrations/maxcube/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, changes come at once

## Supported devices

The heating system MAX! from eQ-3 through its Cube.

## Prerequisites

Switch on the local network in the MAX! software first. The Cube talks to one program at a time: close the MAX! software and anything else that uses it. MAX! is no longer sold, but works without the internet.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **eQ-3 MAX!** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Cube**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Valve** (%)

### Binary sensors

- **Low battery**: on when it is low

### Numbers

- **Wanted temperature**: 4.5 to 30.5 °C

### Selects

- **Mode**: Automatic, Manual, Boost

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Wanted temperature* a little
- **Afterwards** set it back

## Data updates

The hub keeps a connection open, and the device tells about changes at once. To be sure, it also asks every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same devices. Boost is started from here too. Vacation with dates and the weekly programme are left out; the thermostats keep their own.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **eQ-3 MAX!** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
