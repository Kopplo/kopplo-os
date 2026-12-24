**In Home Assistant:** [EnergyZero](https://www.home-assistant.io/integrations/energyzero/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to sign up for. Write what your supplier and the energy tax add to each kWh, without VAT, and the price is what you pay.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Electricity price** (EUR/kWh). It also holds the hours to come.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same service as Home Assistant's *EnergyZero*, without the gas price. Automations can use the price now and the prices ahead, for example *when the price is among the lowest four hours*.
