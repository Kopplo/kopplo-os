# VARTA home battery

**In Home Assistant:** [varta_storage](https://github.com/weaseel/varta_storage), from the community  
**Compared with:** the version of December 2026 (`acc0f7c`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Power from the battery (W), Battery (%), Power from the grid (W), Solar power (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The battery answers on port 502 without any setting. Its number is 255.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *VARTA Storage* reads the same registers. Solar power is there only when the battery has a sensor for it. Reading only.
