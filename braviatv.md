**In Home Assistant:** [Sony Bravia TV](https://www.home-assistant.io/integrations/braviatv/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Sony Bravia TVs with Android TV or Google TV.

## Prerequisites

On the TV: Settings, Network, Home network, IP control. Set **Authentication** to Normal and pre-shared key, and choose a **Pre-shared key** of your own. Switch on **Remote start** too, or the TV cannot be switched on from the hub. Give the TV a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Title**

**Switches**

- **On**
- **Muted**

**Numbers**

- **Volume**: 0 to 100 %

**Selects**

- **Source**: HDMI 1, Player

## Differences from Home Assistant

On and off, volume, mute, input and what is shown, as in Home Assistant with a pre-shared key. Left out are apps, channels, buttons of the remote, and logging in with a code on the screen.
