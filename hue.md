**In Home Assistant:** [Philips Hue](https://www.home-assistant.io/integrations/hue/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Lights  
**Reached:** At home, read now and then

## Prerequisites

Add the integration, then press the round button on the bridge within the time shown.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Battery** (%)

**Binary sensors**

- **Motion**: on when something moves

**Switches**

- **Light**

**Numbers**

- **Brightness**: 1 to 100 %

## Differences from Home Assistant

Home Assistant's *Philips Hue* integration uses the bridge's newer API, which tells changes by itself; this one uses the older one and asks at intervals. Lights can be switched and dimmed. Colours, scenes and rooms are left out, and presses on a dimmer or button come too late to be useful: let the bridge handle them.
