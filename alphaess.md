**In Home Assistant:** [homeassistant-alphaESS](https://github.com/CharlesGillanders/homeassistant-alphaESS), from the community  
**Compared with:** version 0.9.0 (`15235e4`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

AlphaESS SMILE storage systems over Modbus TCP.

## Prerequisites

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. The number of the system is usually 85.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Power from the grid** (W)
- **Battery** (%)
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Power from the battery** (W)
- **Solar power, string 1 to 2** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar power** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community uses AlphaESS' cloud or these registers. Reading only.
