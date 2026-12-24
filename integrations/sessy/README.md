# Sessy

**In Home Assistant:** [ha-sessy](https://github.com/PimDoos/ha-sessy), from the community  
**Compared with:** version 1.0.8 (`e33c750`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery (%), Power from the battery (W), Status, Solar power, phase 1 (W).

**You can change:** Setpoint (-2200 to 1700 W), Strategy (Follow the house, Follow the prices, Eco, Setpoint, Rest).

**An idea:** Charge the battery in the cheap hours and use it in the expensive ones.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The user name and password are on the sticker on the battery. Give the battery a fixed address in your router.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Sessy* uses the same interface and has the P1 dongle and the settings too. The setpoint only counts with the strategy *Setpoint*: plus gives power, minus charges.
