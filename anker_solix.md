**In Home Assistant:** [ha-anker-solix](https://github.com/thomluther/ha-anker-solix), from the community  
**Compared with:** version 3.9.2.2 (`6cc67ec`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Anker SOLIX Solarbank Max AC and X1 over Modbus.

## Prerequisites

Turn on Modbus TCP for the battery in the Anker app.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power, own panels** (W)
- **Solar power, other inverters** (W)
- **Power from the battery** (W)
- **Power from the grid** (W)
- **Battery** (%)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Solar power** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Anker Solix* uses Anker's cloud and MQTT. This one asks the battery itself and reads only.
