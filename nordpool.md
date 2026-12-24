**In Home Assistant:** [Nord Pool](https://www.home-assistant.io/integrations/nordpool/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Electricity prices  
**Reached:** Internet, read now and then

## Prerequisites

Only choose the price area.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Electricity price** (SEK/kWh). It also holds the hours to come.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Nord Pool* integration uses the same source. This one has one price area and gives the same prices, without its lowest, highest and block prices: the add-on *Cheapest hours* and your automations find those from the series. Nord Pool allows private use of the data.
