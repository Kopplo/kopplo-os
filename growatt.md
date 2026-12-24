**In Home Assistant:** [Growatt](https://www.home-assistant.io/integrations/growatt_server/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Growatt inverters over Modbus, with or without battery.

## Prerequisites

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The usual speed is 9600 and the number of the inverter 1. Choose your model in the settings.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Power from the inverter** (W)
- **Power bought** (W)
- **Power sold** (W)
- **Power to the house** (W)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Inverter temperature** (°C)
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Battery** (%)
- **Battery gives** (W)
- **Battery takes** (W)
- **Power from the grid** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's own *Growatt* integration asks Growatt's cloud every five minutes. This one asks the inverter itself, as the community integrations over Modbus do, so it works without the internet. It reads only; the battery's timetable is not changed.
