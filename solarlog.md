**In Home Assistant:** [Solar-Log](https://www.home-assistant.io/integrations/solarlog/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Solar-Log data loggers over Modbus TCP.

## Prerequisites

Turn on Modbus TCP in the logger under *Configuration → Network → Modbus TCP*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Power to the house** (W)
- **Power from the grid** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Solar-Log* integration reads the logger's web interface, with more statistics. This one shows what is needed for automations.
