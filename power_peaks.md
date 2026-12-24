**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

Choose the power that the whole home takes from the grid. How many peaks count, and at which hours, stands in the price list of your grid company.

## Supported functionality

**Sensors**

- **Mean of the peaks** (kW)
- **Highest hour** (kW)
- **This hour so far** (kW)
- **Left before a new peak** (kW)
- **Last month** (kW)

## Differences from Home Assistant

Home Assistant has nothing built in for this; people use a community integration or templates. *Left before a new peak* suits an automation that turns something off.
