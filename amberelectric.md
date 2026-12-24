**In Home Assistant:** [Amber Electric](https://www.home-assistant.io/integrations/amberelectric/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

In Amber's app: *Settings, Developers*, switch on the developer mode; then make a token at app.amber.com.au/developers.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Electricity price** (AUD/kWh). It also holds the hours to come.
- **Renewable now** (%)
- **Price level**
- **Price for sold power** (AUD/kWh). It also holds the hours to come.

**Binary sensors**

- **Price spike**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same as Home Assistant's *Amber Electric*. Automations can use the price now and the prices ahead, for example *when the price is among the lowest four hours*.
