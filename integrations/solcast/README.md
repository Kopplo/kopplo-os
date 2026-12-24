# Solcast (solar forecast)

**In Home Assistant:** [ha-solcast-solar](https://github.com/BJReplay/ha-solcast-solar), from the community  
**Compared with:** version 4.7.0 (`26f58cf`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power forecast (W), Solar energy left today, forecast (kWh), Solar energy tomorrow, forecast (kWh).

It only reads; nothing can be changed.

**An idea:** Compare the days in the history, and start something when the sun shines.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Make a free account at solcast.com as a home owner and describe your roof.
2. Copy the *resource ID* of the roof, and the API key under your account.

The free account allows ten questions a day, so the hub asks every three hours.

## Compared with Home Assistant

*Solcast PV Forecast* from the community keeps the past as well and can correct the forecast by what the panels gave. *Forecast.Solar* needs no account.
