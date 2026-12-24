**In Home Assistant:** [Tibber](https://www.home-assistant.io/integrations/tibber/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

Make an access token at developer.tibber.com.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Price level**
- **Used yesterday** (kWh). It counts up, for the use of a day or a month.
- **Electricity price** (SEK/kWh). It also holds the hours to come.
- **Paid yesterday** (SEK)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same service as Home Assistant's *Tibber* integration: the price you pay with tax and VAT, today and tomorrow, and yesterday's use and cost. The live values of a Tibber Pulse are left out for now; read the meter with *P1 meter* or *HomeWizard* instead.
