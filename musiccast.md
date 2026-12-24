**In Home Assistant:** [MusicCast](https://www.home-assistant.io/integrations/yamaha_musiccast/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Yamaha receivers, soundbars and speakers with MusicCast.

## Prerequisites

Set the device up in the MusicCast app and give it a fixed address in the router. For switching on from the hub, Network Standby must be on in its menu.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Title**
- **Artist**
- **Album**

**Switches**

- **On**
- **Muted**

**Numbers**

- **Volume**: 0 to 100 %

**Selects**

- **Source**: Hdmi1, Net radio, Spotify
- **Sound program**: Straight, Munich

**Buttons**

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**

## Differences from Home Assistant

On and off, volume, mute, source, sound program, what is playing and more zones, as in Home Assistant. Left out are groups over several devices, browsing, tone, sleep timer and lights of the device. It is asked every 20 seconds; Home Assistant is told at once.
