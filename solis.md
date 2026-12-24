**In Home Assistant:** [solis-sensor](https://github.com/hultenvp/solis-sensor), from the community  
**Compared with:** the version of December 2026 (`9cd9bf7`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Solis hybrid and string inverters over Modbus.

## Prerequisites

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The Solis data logger stick also answers on port 502 with some firmware. String inverters without a battery use other registers and are not in this integration yet.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar energy today** (kWh)
- **Solar power** (W)
- **Power from the inverter** (W)
- **Inverter temperature** (°C)
- **Battery** (%)
- **Power to the house** (W)
- **Battery power, without direction** (W)
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Power from the grid** (W)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Power from the battery** (W)

**Binary sensors**

- **Battery is discharging**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration for Solis; the community reads the same registers. Reading only.
