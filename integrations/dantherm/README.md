# Dantherm and Pluggit

**In Home Assistant:** [dantherm](https://github.com/Tvalley71/dantherm), from the community  
**Compared with:** the version of December 2026 (`7c7b6d5`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Supply fan (rpm), Extract fan (rpm), Outdoor air (°C), Supply air (°C), Extract air (°C), Exhaust air (°C), Room (°C), Humidity (%), Bypass, VOC (ppm), Status, Alarm number, Days to a new filter (d).

**You can change:** Mode (Automatic, Manual, Week program), Fan step (0 to 4).

**An idea:** Air more when the humidity or the carbon dioxide rises, and less while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The unit needs a network cable. Modbus TCP is on from the start. Only one program at a time can talk to the unit.

## Compared with Home Assistant

The community integration *Dantherm* reads the same registers. Boost, the week program and accessories (HAC) are left out. The fan step works when the mode is Manual.
