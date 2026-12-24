# Onkyo, Pioneer and Integra receivers

Onkyo, Integra and newer Pioneer receivers with a network connection: on and off, volume, mute, source, what is playing, and zone 2.

**In Home Assistant:** [Onkyo](https://www.home-assistant.io/integrations/onkyo/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, changes come at once

## Supported devices

Onkyo, Integra and newer Pioneer receivers with a network connection.

## Prerequisites

Give the receiver a fixed address in the router, and switch on **Network Standby** in its menu, or it cannot be switched on from the hub. How many steps the volume has differs: 80 on most, 100 or 200 on some; look at the highest number on the receiver's own display. A high volume can break speakers.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Onkyo, Pioneer and Integra receivers** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the receiver**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Steps of the volume from silent to loudest**: From 50 to 200, 80 from the start.
- **Also zone 2**: Off from the start.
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

- **On**
- **Muted**

### Numbers

- **Volume**: 0 to 100 %

### Selects

- **Source**: AM, Aux, Blu-ray, Bluetooth, CD, Cable or satellite, FM, Game, Network, PC, Phono, Streaming box

### Buttons

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**

## Examples

Turn everything off with one automation at night.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Everything off at night

- **When** it is 23:30
- **Then** turn off *On*

### Quieter in the evening

- **When** it is 21:00
- **Then** set *Volume* to 20 %

## Data updates

The hub keeps a connection open, and the device tells about changes at once. To be sure, it also asks every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

On and off, volume, mute, source, what is playing and zone 2, told at once, as in Home Assistant. Left out are zones 3 and 4, sound modes and HDMI outputs.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Onkyo, Pioneer and Integra receivers** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
