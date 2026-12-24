# Solis (Ginlong)

**In Home Assistant:** [solis-sensor](https://github.com/hultenvp/solis-sensor), from the community  
**Compared with:** the version of December 2026 (`9cd9bf7`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar energy in total (kWh), Solar energy today (kWh), Solar power (W), Power from the inverter (W), Inverter temperature (°C), Battery is discharging, Battery (%), Power to the house (W), Battery power, without direction (W), Charged in total (kWh), Discharged in total (kWh), Power from the grid (W), Energy bought (kWh), Energy sold (kWh), Power from the battery (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The Solis data logger stick also answers on port 502 with some firmware. String inverters without a battery use other registers and are not in this integration yet.

## Compared with Home Assistant

Home Assistant has no own integration for Solis; the community reads the same registers. Reading only.
