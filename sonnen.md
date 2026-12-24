**In Home Assistant:** [ha_sonnenbatterie](https://github.com/weltmeyer/ha_sonnenbatterie), from the community  
**Compared with:** version 2026.12.3 (`71d809a`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

sonnenBatterie over the home network.

## Prerequisites

In the battery's own web page, sign in and open *Software integration*: turn on the JSON API, for reading and also for writing if you want to change something, and copy the token.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Power to the house** (W)
- **Power from the grid** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Energy in the battery** (kWh)
- **Status**

**Numbers**

- **Reserve**: 0 to 100 %

**Selects**

- **Mode**: Manual, Self use, Time of use, Optimised

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *sonnenbatterie* uses the same interface. Charging with a fixed power is left out.
