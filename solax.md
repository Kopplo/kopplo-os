**In Home Assistant:** [SolaX Power](https://www.home-assistant.io/integrations/solax/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Prerequisites

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. The Pocket LAN and Wi-Fi dongles of the third generation answer on port 502; otherwise use an RS485 adapter.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power, string 1 to 2** (W)
- **Power from the battery** (W)
- **Battery temperature** (°C)
- **Battery** (%)
- **Power from the grid** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar power** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *SolaX Power* integration reads the dongle's own web page and shows the same values. The community's *SolaX Modbus* uses these registers and can change much more. Reading only here.
