**In Home Assistant:** [Kodi](https://www.home-assistant.io/integrations/kodi/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Kodi media centers (also LibreELEC and CoreELEC).

## Prerequisites

In Kodi: Settings, Services, Control, switch on **Allow remote control via HTTP**, and choose a port, a user name and a password. Give the computer a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Title**
- **Artist**
- **Album**
- **Played so far** (%)

**Switches**

- **Muted**

**Numbers**

- **Volume**: 0 to 100 %

**Buttons**

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**

## Differences from Home Assistant

What is playing, volume, mute and the buttons, as in Home Assistant. Left out are browsing, messages on the screen, seeking, shuffle, and switching the computer on and off. It is asked every 15 seconds; Home Assistant is told at once.
