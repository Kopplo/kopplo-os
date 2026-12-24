# SofarSolar

**In Home Assistant:** [homeassistant-solax-modbus](https://github.com/wills106/homeassistant-solax-modbus), from the community  
**Compared with:** version 2026.12.01 (`b561cd2`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Power from the inverter (W), Power from the grid (W), Solar power, string 1 to 2 (W), Power from the battery (W), Battery (%), Solar energy in total (kWh), Energy bought (kWh), Energy sold (kWh), Solar power (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here.

## Compared with Home Assistant

Home Assistant has no own integration; the community integrations *Solarman* and *SolaX Modbus* read the same registers. Reading only.
