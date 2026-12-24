# WLED

**In Home Assistant:** [WLED](https://www.home-assistant.io/integrations/wled/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Estimated current (A), Wi-Fi signal (%).

**You can change:** Light (on and off), Brightness (1 to 100 %), Preset (0 to 250).

**An idea:** Light up at sunset, or when a door opens.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Nothing to turn on. Home networks that announce the light let the hub find it by itself.

## Compared with Home Assistant

The same API as Home Assistant's *WLED* integration, but asked every 15 seconds instead of kept open. Colours, effects and segments are not shown as values: save the looks that you want as presets in WLED and choose the preset here or in an automation.
