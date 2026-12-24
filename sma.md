**In Home Assistant:** [SMA Solar](https://www.home-assistant.io/integrations/sma/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

SMA inverters over Modbus TCP.

## Prerequisites

Turn on the Modbus TCP server in the inverter's own web page: *Device parameters → External communication → Modbus → TCP server*. The number of the inverter is usually 3.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar energy today** (kWh)
- **Solar power, string 1 to 2** (W)
- **Power from the inverter** (W)
- **Battery current** (A)
- **Battery** (%)
- **Battery voltage** (V)
- **Power bought** (W)
- **Power sold** (W)
- **Inverter temperature** (°C)
- **Solar power** (W)
- **Power from the grid** (W)
- **Power from the battery** (W)

**Binary sensors**

- **Problem**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *SMA Solar* integration logs in to the inverter's web page. This one uses Modbus, which needs no password and also works beside other programs. The values have the same meaning. Reading only.
