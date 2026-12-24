**In Home Assistant:** [Fronius](https://www.home-assistant.io/integrations/fronius/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Prerequisites

1. Switch on the *Solar API* on the inverter's own page, under Communication. On a GEN24 it is off from the start.
2. Give the inverter a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Power from the grid** (W)
- **Power to the house** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Own energy right now** (%)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same local interface as Home Assistant's *Fronius* integration, and like there reading only. This one shows the totals (solar, battery, house, grid); values of each inverter, string and Ohmpilot are left out. The integration *SunSpec* reads the same inverter over Modbus.
