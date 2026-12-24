**In Home Assistant:** [GoodWe Inverter](https://www.home-assistant.io/integrations/goodwe/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

GoodWe hybrid inverters of the ET, EH and BT families over Modbus TCP.

## Prerequisites

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. The LAN module answers on port 502. The number of the inverter is usually 247. The Wi-Fi module without Modbus TCP speaks UDP on port 8899 and does not work here.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power, string 1 to 4** (W)
- **Power to the house** (W)
- **Power from the battery** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar energy today** (kWh)
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Power from the grid** (W)
- **Battery** (%)
- **Solar power** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *GoodWe* integration uses the UDP protocol of the Wi-Fi module and can also change the operating mode. This one uses Modbus TCP and reads only.
