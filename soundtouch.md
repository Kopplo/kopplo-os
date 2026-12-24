**In Home Assistant:** [Bose SoundTouch](https://www.home-assistant.io/integrations/soundtouch/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Bose SoundTouch speakers at home.

## Prerequisites

Give the speaker a fixed address in the router. Bose has ended its cloud for SoundTouch; what is read here works at home without it, but presets that need Bose's service may be silent.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Source**
- **Title**
- **Artist**
- **Album**

**Switches**

- **On**
- **Muted**

**Numbers**

- **Volume**: 0 to 100 %

**Buttons**

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**
- **Preset 1: own music**
- **Preset 2: MockStation**

## Differences from Home Assistant

The same as in Home Assistant: on and off, volume, mute, what is playing, presets and the buttons. Left out are groups of speakers and playing an address. It is asked every 15 seconds; Home Assistant is told at once.
