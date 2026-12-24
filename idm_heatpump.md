**In Home Assistant:** [hacs-idm-heatpump](https://github.com/kodebach/hacs-idm-heatpump), from the community  
**Compared with:** the version of December 2026 (`3a12450`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

iDM heat pumps with the Navigator 2.0 or 10 over Modbus.

## Prerequisites

Turn on Modbus TCP in the Navigator, under *Building management system*, and allow writing if you want to control.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor** (°C)
- **Fault number**
- **Heat storage** (°C)
- **Hot water, bottom** (°C)
- **Hot water, top** (°C)
- **Supply line** (°C)
- **Return** (°C)
- **Heat source in** (°C)
- **Heat source out** (°C)
- **Heating circuit A** (°C)
- **Room** (°C)
- **Heat power** (W)
- **Power** (W)
- **Heat in total** (kWh). It counts up, for the use of a day or a month.

**Numbers**

- **Solar surplus for the heat pump**: 0 to 20 kW
- **Hot water, wanted**: 35 to 60 °C
- **Room temperature, circuit A**: 15 to 30 °C

**Selects**

- **Mode**: Standby, Automatic, Away, Holiday, Only hot water, Only heating and cooling

## Differences from Home Assistant

The community integration *iDM heat pump* reads the same registers. Zones, cooling circuits and more than one heating circuit are left out. *Solar surplus* tells the heat pump how much sun is left over; an automation can set it from your solar integration. Change settings with care: a heat pump answers slowly, and small steps are best.
