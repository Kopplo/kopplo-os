# HEOS

HEOS speakers and receivers from Denon and Marantz: what is playing on each, volume, mute, and play, pause, next and previous.

**In Home Assistant:** [Denon HEOS](https://www.home-assistant.io/integrations/heos/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, changes come at once

## Supported devices

HEOS speakers and receivers from Denon and Marantz.

## Prerequisites

Give one of the HEOS devices a fixed address in the router, best one with a cable. The hub finds all the others through it. For on and off, source and the loudness of a receiver, use the integration for Denon and Marantz receivers.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **HEOS** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of one HEOS device**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Title**
- **Artist**
- **Album**

### Switches

- **Muted**

### Numbers

- **Volume**: 0 to 100 %

### Buttons

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**

## Examples

Turn everything off with one automation at night.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Quieter in the evening

- **When** it is 21:00
- **Then** set *Volume* to 20 %

## Data updates

The hub keeps a connection open, and the device tells about changes at once. To be sure, it also asks every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

What is playing, volume, mute and the buttons for each speaker, told at once, as in Home Assistant. Left out are groups, favourites, browsing, repeat and shuffle, and signing in.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **HEOS** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
