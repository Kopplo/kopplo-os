**In Home Assistant:** [ha-solcast-solar](https://github.com/BJReplay/ha-solcast-solar), from the community  
**Compared with:** version 4.7.0 (`26f58cf`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** Internet, read now and then

## Prerequisites

1. Make a free account at solcast.com as a home owner and describe your roof.
2. Copy the *resource ID* of the roof, and the API key under your account.

The free account allows ten questions a day, so the hub asks every three hours.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power forecast** (W). It also holds the hours to come.
- **Solar energy left today, forecast** (kWh)
- **Solar energy tomorrow, forecast** (kWh)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

*Solcast PV Forecast* from the community keeps the past as well and can correct the forecast by what the panels gave. *Forecast.Solar* needs no account.
