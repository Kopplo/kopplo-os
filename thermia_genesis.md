**In Home Assistant:** [thermiagenesis](https://github.com/JanJoh/thermiagenesis), from the community  
**Compared with:** version 1.3.2 (`bf955a8`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Thermia Atlas, Calibra, Mega and other Genesis heat pumps over Modbus.

## Prerequisites

Turn on the BMS connection in the heat pump's service menu and choose Modbus TCP. The heat pump needs a network cable.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Compressor speed** (rpm)
- **Brine in** (°C)
- **Brine out** (°C)
- **Supply line** (°C)
- **Outdoor** (°C)
- **Hot water, top** (°C)
- **Hot water, lower** (°C)
- **Hot water** (°C)
- **Buffer tank** (°C)
- **Compressor** (%)
- **Room** (°C)
- **From the house** (°C)
- **To the house** (°C)
- **Compressor running time** (h)
- **Electricity for heating today** (kWh)
- **Heat for heating today** (kWh)
- **Electricity for hot water today** (kWh)
- **Heat for hot water today** (kWh)

**Binary sensors**

- **Alarm, class A**
- **Alarm, class B**

**Switches**

- **Hot water allowed**
- **Heating allowed**

**Numbers**

- **Comfort wheel**: 10 to 30 °C
- **Hot water starts at**: 30 to 60 °C
- **Hot water stops at**: 35 to 65 °C

## Differences from Home Assistant

The community integration *Thermia Genesis* reads the same registers. Heat pumps with *Thermia Online* that lack Modbus are not covered. Extra mixing valves, pool and gear limits are left out. Change settings with care: a heat pump answers slowly, and small steps are best.
