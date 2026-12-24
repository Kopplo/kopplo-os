# OpenDTU (Hoymiles)

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Solar energy today (kWh), Solar energy in total (kWh), In contact, Producing, Limit (%).

It only reads; nothing can be changed.

**An idea:** Compare the days in the history, and start something when the sun shines.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Set up the inverters in the OpenDTU first. If you have turned off reading without a login there, fill in the password.

## Compared with Home Assistant

In Home Assistant an OpenDTU is connected through MQTT and shows itself there; with a broker at home the integration *MQTT* does the same here, with more values. This one needs no broker. Limiting the inverters is left out.
