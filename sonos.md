**In Home Assistant:** [Sonos](https://www.home-assistant.io/integrations/sonos/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Sonos speakers at home.

## Prerequisites

Give the speaker a fixed address in the router. Add this integration once for each room. In the Sonos app, under Privacy and Security, connections at home (UPnP) must be allowed.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Title**
- **Artist**
- **Album**
- **Room**

**Binary sensors**

- **In a group**

**Switches**

- **Muted**

**Numbers**

- **Volume**: 0 to 100 %
- **Bass**: -10 to 10
- **Treble**: -10 to 10

**Buttons**

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**

## Differences from Home Assistant

What is playing, volume, mute, bass, treble, and the buttons, as in Home Assistant. In a group, the buttons go to the speaker that leads. Left out are making groups, favourites, spoken messages, the settings of soundbars, alarms and batteries. The speaker is asked every 20 seconds; Home Assistant is told at once.
