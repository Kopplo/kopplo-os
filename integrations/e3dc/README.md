# E3/DC

**In Home Assistant:** [hacs-e3dc](https://github.com/torbennehmer/hacs-e3dc), from the community  
**Compared with:** version 4.0.0 (`5e805e2`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Power from the battery (W), Power to the house (W), Power from the grid (W), Solar power, other inverters (W), Battery (%).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus in the power station under *Functions*, *Modbus* with the protocol *E3/DC* (simple mode), and TCP.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *E3DC* uses E3/DC's RSCP protocol with login and can also change the settings. This one reads only.
