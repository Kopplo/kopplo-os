**In Home Assistant:** [ha-marstek-local-api](https://github.com/jaapp/ha-marstek-local-api), from the community  
**Compared with:** version 1.2.0.rc7 (`624881c`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Marstek Venus E and Venus A plug-in batteries over Modbus.

## Prerequisites

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. Choose your model in the settings: the generations of the Venus E and the Venus A have their values at different places.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **Power from the battery** (W)
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community reads the same registers. Reading only.
