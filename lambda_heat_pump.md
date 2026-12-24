**In Home Assistant:** [lambda_heat_pumps](https://github.com/GuidoJeuken-6512/lambda_heat_pumps), from the community  
**Compared with:** version 3.8.0 (`616030c`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Lambda Eureka and Zewotherm heat pumps over Modbus.

## Prerequisites

Turn on Modbus TCP in the heat pump's display and give it a fixed address. For the solar surplus the installer chooses *E-Manager, Modbus client* as the source. The software of the heat pump decides how the energy meters are read: if they are far too large, choose the other software in the settings.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor** (°C)
- **Power for the whole system** (W)
- **Status**
- **Supply line** (°C)
- **Return** (°C)
- **Heat source in** (°C)
- **Heat source out** (°C)
- **Compressor** (%)
- **Heat power** (kW)
- **Compressor power** (W)
- **COP now**
- **Electricity in total** (kWh). It counts up, for the use of a day or a month.
- **Heat in total** (kWh). It counts up, for the use of a day or a month.
- **Hot water, top** (°C)
- **Hot water, bottom** (°C)
- **Buffer tank, top** (°C)
- **Buffer tank, bottom** (°C)
- **Heating circuit** (°C)

**Numbers**

- **Solar surplus for the heat pump**: 0 to 20000 W
- **Hot water, wanted**: 35 to 60 °C

## Differences from Home Assistant

The community integration *Lambda heat pumps* reads the same registers and finds out how many modules there are. This one covers one heat pump, one tank, one buffer and one heating circuit. The heat pump forgets the solar surplus after a few minutes, so the hub repeats it every minute. Change settings with care: a heat pump answers slowly, and small steps are best.
