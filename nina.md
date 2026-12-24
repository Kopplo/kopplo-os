**In Home Assistant:** [NINA](https://www.home-assistant.io/integrations/nina/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Look up the regional key (Regionalschlüssel, ARS) of your district, for example 091620000000 for Munich. The first five digits are enough.

This is a help, not a replacement for the app or for sirens: a warning can come some minutes late, and never when your internet is down.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Warnings**
- **Severity**
- **Most serious warning**
- **Sent by**

**Binary sensors**

- **Warning**: on when it is not safe

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant makes several places for warnings, with description and advice. Here the most serious one is shown, with the number of warnings. The filter by area is left out.
