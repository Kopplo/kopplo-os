**In Home Assistant:** [Onkyo](https://www.home-assistant.io/integrations/onkyo/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, changes come at once

## Supported devices

Onkyo, Integra and newer Pioneer receivers with a network connection.

## Prerequisites

Give the receiver a fixed address in the router, and switch on **Network Standby** in its menu, or it cannot be switched on from the hub. How many steps the volume has differs: 80 on most, 100 or 200 on some; look at the highest number on the receiver's own display. A high volume can break speakers.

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

- **Source**: AM, Aux, Blu-ray, Bluetooth, CD, Cable or satellite, FM, Game, Network, PC, Phono, Streaming box

**Buttons**

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**

## Differences from Home Assistant

On and off, volume, mute, source, what is playing and zone 2, told at once, as in Home Assistant. Left out are zones 3 and 4, sound modes and HDMI outputs.
