# Music Player Daemon (MPD)

The music player MPD, also in moOde, Volumio and Mopidy: volume, what is playing and buttons.

**In Home Assistant:** [Music Player Daemon (MPD)](https://www.home-assistant.io/integrations/mpd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, changes come at once

## Supported devices

The music player MPD, also in moOde, Volumio and Mopidy.

## Prerequisites

The player must listen on the network: `bind_to_address` in its settings. A password is sent without encryption, so it only protects against mistakes.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Music Player Daemon (MPD)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the player**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `6600` from the start.
- **Password, if one is set**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Title**
- **Artist**
- **Album**
- **In the queue**

### Switches

- **In random order**
- **Repeat**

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

The hub keeps a connection open, and the device tells about changes at once. To be sure, it also asks every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Volume, playback and what is playing as there. Playlists, outputs and pictures are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Music Player Daemon (MPD)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
