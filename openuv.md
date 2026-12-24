**In Home Assistant:** [OpenUV](https://www.home-assistant.io/integrations/openuv/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at openuv.io. It allows 50 questions a day, which is enough for one an hour.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **UV index**
- **UV level**
- **Highest UV index today**
- **Ozone layer** (DU)
- **Time without protection** (min)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *OpenUV* shows the time without protection for all six skin types and when protection is needed. It asks only when an automation tells it to; here it is once an hour.
