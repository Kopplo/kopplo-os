# SMA

**In Home Assistant:** [SMA Solar](https://www.home-assistant.io/integrations/sma/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Problem, Solar energy in total (kWh), Solar energy today (kWh), Solar power, string 1 to 2 (W), Power from the inverter (W), Battery current (A), Battery (%), Battery voltage (V), Power bought (W), Power sold (W), Inverter temperature (°C), Solar power (W), Power from the grid (W), Power from the battery (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on the Modbus TCP server in the inverter's own web page: *Device parameters → External communication → Modbus → TCP server*. The number of the inverter is usually 3.

## Compared with Home Assistant

Home Assistant's *SMA Solar* integration logs in to the inverter's web page. This one uses Modbus, which needs no password and also works beside other programs. The values have the same meaning. Reading only.
