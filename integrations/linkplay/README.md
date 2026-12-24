# WiiM and LinkPlay

**In Home Assistant:** [LinkPlay](https://www.home-assistant.io/integrations/linkplay/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Title, Artist, Album.

**You can change:** Volume (0 to 100 %), Muted (on and off), Source (Bluetooth, Coaxial, HDMI, Line in, Network, Optical, Phono, USB), Play (press), Pause (press), Stop (press), Next (press), Previous (press), Play a preset (None, 1, 2, 3, 4, 5, 6).

**An idea:** Turn everything off with one automation at night.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Set the player up in its own app and give it a fixed address in the router. WiiM and newer players only talk encrypted; for older ones, choose the plain connection. An input that the player does not have does nothing.

## Compared with Home Assistant

What is playing, volume, mute, input, presets and the buttons, as in Home Assistant's LinkPlay and WiiM integrations. Left out are groups, the equaliser, repeat and shuffle, and playing an address.
