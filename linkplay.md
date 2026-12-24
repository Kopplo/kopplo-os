**In Home Assistant:** [LinkPlay](https://www.home-assistant.io/integrations/linkplay/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

WiiM, Arylic, Audio Pro, iEAST and other speakers and streamers with LinkPlay.

## Prerequisites

Set the player up in its own app and give it a fixed address in the router. WiiM and newer players only talk encrypted; for older ones, choose the plain connection. An input that the player does not have does nothing.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Title**
- **Artist**
- **Album**

**Switches**

- **Muted**

**Numbers**

- **Volume**: 0 to 100 %

**Selects**

- **Source**: Bluetooth, Coaxial, HDMI, Line in, Network, Optical, Phono, USB
- **Play a preset**: None, 1, 2, 3, 4, 5, 6

**Buttons**

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**

## Differences from Home Assistant

What is playing, volume, mute, input, presets and the buttons, as in Home Assistant's LinkPlay and WiiM integrations. Left out are groups, the equaliser, repeat and shuffle, and playing an address.
