**In Home Assistant:** [Yamaha Network Receivers](https://www.home-assistant.io/integrations/yamaha/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Yamaha network receivers from about 2010 to 2015, such as RX-V and RX-A.

## Prerequisites

For receivers without MusicCast. Newer ones use the integration *MusicCast*. Switch on network standby in the receiver, or it cannot be turned on from here.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**

**Switches**

- **On**
- **Muted**

**Numbers**

- **Volume**: 0 to 100 %

**Selects**

- **Source**: HDMI1, AV1

## Differences from Home Assistant

Power, volume, source as there; 100 % is 0 dB, which is very loud. More zones, scenes, sound programs and network radio are left out.
