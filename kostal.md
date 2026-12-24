**In Home Assistant:** [Kostal Plenticore Solar Inverter](https://www.home-assistant.io/integrations/kostal_plenticore/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Kostal Plenticore and Piko IQ inverters over Modbus TCP.

## Prerequisites

Turn on Modbus in the inverter's own web page under *Settings → Modbus / SunSpec (TCP)*, with byte order *little-endian (CDAB)*, which is the default. The number of the inverter is 71 and the port 1502; write the address with the port, such as 192.168.1.50:1502.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power from the solar strings** (W)
- **House, from the battery** (W)
- **House, from the grid** (W)
- **House, from the sun** (W)
- **Power from the inverter** (W)
- **Power from the grid** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar energy today** (kWh)
- **Battery** (%)
- **Power from the battery** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Kostal Plenticore* integration logs in to the inverter's web page and can change the battery's reserve. This one uses Modbus without a password and reads only.
