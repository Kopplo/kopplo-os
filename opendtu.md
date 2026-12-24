**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Hoymiles, TSUN and Solenso microinverters through an OpenDTU.

## Prerequisites

Set up the inverters in the OpenDTU first. If you have turned off reading without a login there, fill in the password.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Limit** (%)

**Binary sensors**

- **In contact**: on while connected
- **Producing**: on when there is power

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

In Home Assistant an OpenDTU is connected through MQTT and shows itself there; with a broker at home the integration *MQTT* does the same here, with more values. This one needs no broker. Limiting the inverters is left out.
