# Solar-Log

**In Home Assistant:** [Solar-Log](https://www.home-assistant.io/integrations/solarlog/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Solar energy in total (kWh), Power to the house (W), Power from the grid (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus TCP in the logger under *Configuration → Network → Modbus TCP*.

## Compared with Home Assistant

Home Assistant's *Solar-Log* integration reads the logger's web interface, with more statistics. This one shows what is needed for automations.
