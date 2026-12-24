**In Home Assistant:** [MeteoAlarm](https://www.home-assistant.io/integrations/meteoalarm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Write the region exactly as it is written at meteoalarm.org. A wrong name looks the same as no warnings, so check it on a day when your region has one.

The list of a large country can be too long for the hub on a stormy day; the values are then empty, and the log says why. For Sweden, Norway, Germany and the USA the integrations **SMHI**, **MET Norway alerts**, **DWD** and **NWS** are lighter.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Warnings**
- **Most serious warning**
- **Severity**
- **Begins**
- **Ends**

**Binary sensors**

- **Warning**: on when it is not safe

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same warning, without the long description and advice. Home Assistant can choose the language; here it is the one in the list.
