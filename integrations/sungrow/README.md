# Sungrow

**In Home Assistant:** [Sungrow-SHx-Inverter-Modbus-Home-Assistant](https://github.com/mkaiser/Sungrow-SHx-Inverter-Modbus-Home-Assistant), from the community  
**Compared with:** version 1.0.4 (`c3aca3f`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Power to the house (W), Power from the grid (W), Power from the battery (W), Battery (%), Solar energy today (kWh), Solar energy in total (kWh), Energy bought (kWh), Energy sold (kWh), Charged in total (kWh), Discharged in total (kWh).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. For the hybrid inverters SH. Connect the inverter's own LAN port to the network where you can; the WiNet-S stick answers on some versions of its software only.
2. Give the inverter a fixed address in the router.

## Compared with Home Assistant

Home Assistant has no own integration; the community has a well-known package of YAML for the same registers, which can also steer the battery. This one is reading only.
