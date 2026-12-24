# Sonos

Sonos speakers at home: what is playing, volume, mute, bass and treble, loudness, and play, pause, next and previous.

**In Home Assistant:** [Sonos](https://www.home-assistant.io/integrations/sonos/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Sonos speakers at home.

## Prerequisites

Give the speaker a fixed address in the router. Add this integration once for each room. In the Sonos app, under Privacy and Security, connections at home (UPnP) must be allowed.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Sonos** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the speaker**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Title**
- **Artist**
- **Album**
- **Room**

### Binary sensors

- **In a group**

### Switches

- **Muted**

### Numbers

- **Volume**: 0 to 100 %
- **Bass**: -10 to 10
- **Treble**: -10 to 10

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

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

What is playing, volume, mute, bass, treble, and the buttons, as in Home Assistant. In a group, the buttons go to the speaker that leads. Left out are making groups, favourites, spoken messages, the settings of soundbars, alarms and batteries. The speaker is asked every 20 seconds; Home Assistant is told at once.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Sonos** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
