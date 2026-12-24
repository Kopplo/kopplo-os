**In Home Assistant:** [WLED](https://www.home-assistant.io/integrations/wled/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Lights  
**Reached:** At home, read now and then

## Supported devices

LED strips with WLED.

## Prerequisites

Nothing to turn on. Home networks that announce the light let the hub find it by itself.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Estimated current** (A)
- **Wi-Fi signal** (%)

**Switches**

- **Light**

**Numbers**

- **Brightness**: 1 to 100 %
- **Preset**: 0 to 250

## Differences from Home Assistant

The same API as Home Assistant's *WLED* integration, but asked every 15 seconds instead of kept open. Colours, effects and segments are not shown as values: save the looks that you want as presets in WLED and choose the preset here or in an automation.
