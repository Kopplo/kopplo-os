**In Home Assistant:** [Spain electricity hourly pricing (PVPC)](https://www.home-assistant.io/integrations/pvpc_hourly_pricing/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to sign up for. Tomorrow's prices come in the evening, about 20:15.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Electricity price** (EUR/kWh). It also holds the hours to come.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same prices as Home Assistant's *Spain electricity hourly pricing (PVPC)* without its key for the extra values. For a contract by the market price, use *Energy-Charts* with the area ES. Automations can use the price now and the prices ahead, for example *when the price is among the lowest four hours*.
