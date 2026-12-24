# Fronius

**In Home Assistant:** [Fronius](https://www.home-assistant.io/integrations/fronius/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Power from the grid (W), Power to the house (W), Power from the battery (W), Battery (%), Solar energy today (kWh), Solar energy in total (kWh), Own energy right now (%).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Switch on the *Solar API* on the inverter's own page, under Communication. On a GEN24 it is off from the start.
2. Give the inverter a fixed address in the router.

## Compared with Home Assistant

The same local interface as Home Assistant's *Fronius* integration, and like there reading only. This one shows the totals (solar, battery, house, grid); values of each inverter, string and Ohmpilot are left out. The integration *SunSpec* reads the same inverter over Modbus.
