**In Home Assistant:** [ha-ferroamp](https://github.com/henricm/ha-ferroamp), from the community  
**Compared with:** version 1.19.0 (`a405021`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

The Swedish EnergyHub over Modbus TCP.

## Prerequisites

Modbus TCP has to be turned on in the EnergyHub: ask Ferroamp's support or your installer.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Voltage, phase 1 to 3** (V)
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Power from the grid** (W)
- **Current from the grid, phase 1 to 3** (A)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar power** (W)
- **Battery** (%)
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Power from the battery** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community's *Ferroamp* uses the MQTT interface (ExtApi), which needs its own login and can also steer the battery. Reading only here.
