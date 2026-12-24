# Bond

**In Home Assistant:** [Bond](https://www.home-assistant.io/integrations/bond/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can change:** On (on and off), Speed (1 to 6), Direction (Forward, Reverse), Lamp (on and off), Brightness (1 to 100 %), Stop (press), Open (0 to 100 %), Close (press), Preset (press), Flame (1 to 100 %).

**An idea:** Turn things on by time, price or another value.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The token stands in the Bond Home app, in the settings of the bridge under Advanced Settings. Bond only sends to most things and does not hear back, so what is shown is what it believes: it is wrong after the old remote has been used.

## Compared with Home Assistant

Fans, lamps, shades, fireplaces and generic devices, as in Home Assistant. New devices are found after a restart of the integration. Left out are groups, tilting, up and down lamps on their own, telling Bond that it is wrong, and news over UDP (it is asked every half minute instead).
