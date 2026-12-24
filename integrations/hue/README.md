# Philips Hue

**In Home Assistant:** [Philips Hue](https://www.home-assistant.io/integrations/hue/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Motion, Battery (%).

**You can change:** Light (on and off), Brightness (1 to 100 %).

**An idea:** Light up at sunset, or when a door opens.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Add the integration, then press the round button on the bridge within the time shown.

## Compared with Home Assistant

Home Assistant's *Philips Hue* integration uses the bridge's newer API, which tells changes by itself; this one uses the older one and asks at intervals. Lights can be switched and dimmed. Colours, scenes and rooms are left out, and presses on a dimmer or button come too late to be useful: let the bridge handle them.
