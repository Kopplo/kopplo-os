**In Home Assistant:** [Nord Pool](https://www.home-assistant.io/integrations/nordpool/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** yes  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

Only choose the price area, SE1 to SE4.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Electricity price** (SEK/kWh). It also holds the hours to come.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration for this service; its *Nord Pool* integration has the same prices. They are without VAT, taxes and grid fees; the hub's page adds them where you want.
