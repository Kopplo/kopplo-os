**In Home Assistant:** [ha-sessy](https://github.com/PimDoos/ha-sessy), from the community  
**Compared with:** version 1.0.8 (`e33c750`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Sessy home batteries over the home network.

## Prerequisites

The user name and password are on the sticker on the battery. Give the battery a fixed address in your router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **Power from the battery** (W)
- **Status**
- **Solar power, phase 1** (W)

**Numbers**

- **Setpoint**: -2200 to 1700 W

**Selects**

- **Strategy**: Follow the house, Follow the prices, Eco, Setpoint, Rest

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Sessy* uses the same interface and has the P1 dongle and the settings too. The setpoint only counts with the strategy *Setpoint*: plus gives power, minus charges.
