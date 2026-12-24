**In Home Assistant:** [Squeezebox (Lyrion Music Server)](https://www.home-assistant.io/integrations/squeezebox/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Players of a Lyrion Music Server, formerly Logitech Media Server.

## Prerequisites

The server must run on another computer in the home. Give that computer a fixed address in the router. A login is only needed when password protection is on in the server's settings.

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

**Buttons**

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**

## Differences from Home Assistant

All players with on and off, volume, mute, what is playing and the buttons, as in Home Assistant. Left out are groups, browsing, alarms, shuffle and repeat, and the values of the server itself.
