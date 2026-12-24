# GoodWe

**In Home Assistant:** [GoodWe Inverter](https://www.home-assistant.io/integrations/goodwe/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power, string 1 to 2 (W), Power to the house (W), Power from the battery (W), Solar energy in total (kWh), Solar energy today (kWh), Energy sold (kWh), Energy bought (kWh), Charged in total (kWh), Discharged in total (kWh), Power from the grid (W), Battery (%), Solar power (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. The LAN module answers on port 502. The number of the inverter is usually 247. The Wi-Fi module without Modbus TCP speaks UDP on port 8899 and does not work here.

## Compared with Home Assistant

Home Assistant's *GoodWe* integration uses the UDP protocol of the Wi-Fi module and can also change the operating mode. This one uses Modbus TCP and reads only.
