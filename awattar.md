**In Home Assistant:** [ha_epex_spot](https://github.com/mampfes/ha_epex_spot), from the community  
**Compared with:** version 4.1.0 (`72fb547`)  
**Tried on a real device:** not yet  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to sign up for. Write what your supplier, the grid and the state add to each kWh, and the VAT, and the price is what you pay.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Electricity price** (EUR/kWh). It also holds the hours to come.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

*EPEX Spot* from the community can choose among several sources; aWATTar is one of them. For Germany and Austria there are also *Nord Pool*, *Energy-Charts* and *Tibber*. Automations can use the price now and the prices ahead, for example *when the price is among the lowest four hours*.
