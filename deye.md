**In Home Assistant:** [ha-solarman](https://github.com/davidrapan/ha-solarman), from the community  
**Compared with:** the version of December 2026 (`abe7c07`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Prerequisites

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The logger stick of Deye speaks its own protocol on port 8899 and does not work here; use the inverter's RS485 port. Choose your model in the settings: inverters with one phase, with three phases and with a high voltage battery have their values at different places.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Battery temperature** (°C)
- **Battery** (%)
- **Power from the battery** (W)
- **Power from the grid** (W)
- **Power from the inverter** (W)
- **Power to the house** (W)
- **Solar power, string 1 to 4** (W)
- **Solar power** (W)

**Binary sensors**

- **Follow the timetable**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Solarman* reads the same registers through the logger stick. Reading only.
