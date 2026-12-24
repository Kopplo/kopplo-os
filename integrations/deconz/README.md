# deCONZ

**In Home Assistant:** [deCONZ](https://www.home-assistant.io/integrations/deconz/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Energy (kWh), Temperature (°C), Battery (%), Valve (%), Button, Light (lx), Humidity (%).

**You can change:** Light (on and off), Brightness (1 to 100 %), Colour of white (2000 to 6500 K), Locked (on and off), Position (0 to 100 %), Stop (press), Wanted temperature (5 to 35 °C), Mode (off, auto, heat, cool), Child lock (on and off), Any light on (on and off), Scene (Evening).

**An idea:** Turn things on by time, price or another value.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Add the integration, then open Phoscon, **Settings, Gateway, Advanced**, and press **Authenticate app** within a minute. The gateway keeps its own list of devices: new ones are added in Phoscon.

## Compared with Home Assistant

The same devices by the same way, and changes come at once. Buttons show the number of the last press, such as 1002, which an automation can use. Colours, sirens, fans and the alarm panel are left out. Home Assistant also has *ZHA* and *Zigbee2MQTT*; Zigbee2MQTT works with this hub through the MQTT integration.
