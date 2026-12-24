**In Home Assistant:** [Nightscout](https://www.home-assistant.io/integrations/nightscout/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home and internet, read now and then

## Supported devices

Blood sugar from your own Nightscout page.

## Prerequisites

Make a token in Nightscout under Admin tools, Subjects, with the role *readable*, when the page is not open to all.

**Do not use this for treatment or as an alarm.** The hub can be off, the internet can be down, and a reading can be old.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Blood sugar** (mmol/L)
- **Change** (mmol/L)
- **Heading**
- **Measured**
- **Age of the reading** (min)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same values. The limits for high and low are left out: make an automation with your own.
