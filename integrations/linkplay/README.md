# WiiM and LinkPlay

WiiM, Arylic, Audio Pro, iEAST and other speakers and streamers with LinkPlay: what is playing, volume, mute, input, presets and the buttons.

**In Home Assistant:** [LinkPlay](https://www.home-assistant.io/integrations/linkplay/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

WiiM, Arylic, Audio Pro, iEAST and other speakers and streamers with LinkPlay.

## Prerequisites

Set the player up in its own app and give it a fixed address in the router. WiiM and newer players only talk encrypted; for older ones, choose the plain connection. An input that the player does not have does nothing.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **WiiM and LinkPlay** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the player**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Connection**: One of: Encrypted (WiiM and newer), Plain (older ones). `Encrypted (WiiM and newer)` from the start.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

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

### Selects

- **Source**: Bluetooth, Coaxial, HDMI, Line in, Network, Optical, Phono, USB
- **Play a preset**: None, 1, 2, 3, 4, 5, 6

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

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

What is playing, volume, mute, input, presets and the buttons, as in Home Assistant's LinkPlay and WiiM integrations. Left out are groups, the equaliser, repeat and shuffle, and playing an address.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **WiiM and LinkPlay** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
