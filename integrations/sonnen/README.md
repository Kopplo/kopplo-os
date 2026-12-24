# sonnenBatterie

**In Home Assistant:** [ha_sonnenbatterie](https://github.com/weltmeyer/ha_sonnenbatterie), from the community  
**Compared with:** version 2026.12.3 (`71d809a`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Power to the house (W), Power from the grid (W), Power from the battery (W), Battery (%), Energy in the battery (kWh), Status.

**You can change:** Mode (Manual, Self use, Time of use, Optimised), Reserve (0 to 100 %).

**An idea:** Charge the battery in the cheap hours and use it in the expensive ones.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In the battery's own web page, sign in and open *Software integration*: turn on the JSON API, for reading and also for writing if you want to change something, and copy the token.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *sonnenbatterie* uses the same interface. Charging with a fixed power is left out.
