**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

EcoTracker reading head for digital electricity meters.

## Prerequisites

In the everHome app, turn on *Local HTTP server* for the EcoTracker.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power from the grid** (W)
- **Power from the grid, average** (W)
- **Power, phase 1 to 3** (W)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community reads the same address.
