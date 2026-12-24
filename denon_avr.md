**In Home Assistant:** [Denon AVR Network Receivers](https://www.home-assistant.io/integrations/denonavr/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, changes come at once

## Supported devices

Denon and Marantz receivers with a network connection.

## Prerequisites

Give the receiver a fixed address in the router, and set **Network Control** (or IP Control) to Always On in its menu, or it cannot be switched on from the hub. Only one program at a time can use this connection on many models. A high volume can break speakers: set a highest volume in the receiver.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Sound mode**

**Switches**

- **On**
- **Muted**

**Numbers**

- **Volume**: 0 to 100 %

**Selects**

- **Source**: 8K, Aux 1, Aux 2, Blu-ray, Bluetooth, CD, Cable or satellite, DVD, Game, Media player, Network, Phono

## Differences from Home Assistant

On and off, volume, mute, source and sound mode, and zone 2, as in Home Assistant, told by the receiver at once. Left out are zone 3, choosing the sound mode, what is playing from the network (use HEOS for that), and the names given to the sources.
