# Deye and Sunsynk, three phases

**In Home Assistant:** [ha-solarman](https://github.com/davidrapan/ha-solarman), from the community  
**Compared with:** the version of December 2026 (`abe7c07`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Follow the timetable, Charged in total (kWh), Discharged in total (kWh), Energy bought (kWh), Energy sold (kWh), Solar energy in total (kWh), Battery temperature (°C), Battery (%), Power from the battery (W), Power from the grid (W), Power from the inverter (W), Power to the house (W), Solar power, string 1 to 2 (W), Solar power (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The logger stick of Deye speaks its own protocol on port 8899 and does not work here; use the inverter's RS485 port. For inverters with a high voltage battery the solar power is shown ten times too low.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Solarman* reads the same registers through the logger stick. Reading only.
