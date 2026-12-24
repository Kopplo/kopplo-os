**In Home Assistant:** [P1 Monitor](https://www.home-assistant.io/integrations/p1_monitor/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

A meter read by the program P1 Monitor (ztatz.nl).

## Prerequisites

For the free program P1 Monitor on a Raspberry Pi or a server. With a reader from HomeWizard, SlimmeLezer or similar, use the integration for that instead.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power from the grid** (W)
- **Bought in total** (kWh). It counts up, for the use of a day or a month.
- **Sold in total** (kWh). It counts up, for the use of a day or a month.
- **Tariff now**
- **Gas** (m³)
- **Power, phase 1 to 3** (kW)
- **Sold now, phase 1 to 3** (kW)
- **Current 1 to 3** (A)
- **Voltage 1 to 3** (V)
- **Water in total** (m³)
- **Water today** (L)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same values. Your prices in the program are left out: use an energy price here.
