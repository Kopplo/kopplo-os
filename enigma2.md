**In Home Assistant:** [Enigma2 (OpenWebif)](https://www.home-assistant.io/integrations/enigma2/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Satellite and cable receivers with Enigma2 and OpenWebif, such as Dreambox, Vu+ and GigaBlue.

## Prerequisites

The receiver needs the plugin **OpenWebif**, which most images already have. Give it a fixed address in the router. If the plugin asks for a login, write it here.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Source**
- **Title**
- **Program ends**

**Binary sensors**

- **Recording**: on while it runs

**Switches**

- **On**
- **Muted**

**Numbers**

- **Volume**: 0 to 100 %

**Buttons**

- **Next channel**
- **Previous channel**

## Differences from Home Assistant

On and off, channel, program, recording, volume and mute, as in Home Assistant. Left out are the list of channels to choose from, pictures, deep sleep and messages on the screen.
