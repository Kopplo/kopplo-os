# SolaX

**In Home Assistant:** [SolaX Power](https://www.home-assistant.io/integrations/solax/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power, string 1 to 2 (W), Power from the battery (W), Battery temperature (°C), Battery (%), Power from the grid (W), Solar energy in total (kWh), Solar power (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. The Pocket LAN and Wi-Fi dongles of the third generation answer on port 502; otherwise use an RS485 adapter.

## Compared with Home Assistant

Home Assistant's *SolaX Power* integration reads the dongle's own web page and shows the same values. The community's *SolaX Modbus* uses these registers and can change much more. Reading only here.
