**In Home Assistant:** [ctc-ecozenith-hacs](https://github.com/mskorge/ctc-ecozenith-hacs), from the community  
**Compared with:** version 0.2.3 (`8f0c573`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

CTC EcoZenith i255, i360 and i555 heat pumps over Modbus.

## Prerequisites

In the CTC's display: *Advanced*, *Settings*, *Communication*. Choose Modbus TCP, or connect RS485 to an adapter for the network. The integration is made after the i360; other models with the same menu use the same registers.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor** (°C)
- **Hot water** (°C)
- **Supply line** (°C)
- **Supply line, wanted** (°C)
- **Return** (°C)
- **Status**
- **Out of the heat pump** (°C)
- **Into the heat pump** (°C)
- **Degree minutes**
- **Electric heater** (kW)
- **Compressor** (rps)
- **Room** (°C)
- **Tank, lower** (°C)
- **Tank, upper** (°C)
- **Power** (kW)

**Numbers**

- **Room temperature, wanted**: 10 to 30 °C

**Selects**

- **Hot water**: Economy, Normal, Comfort

## Differences from Home Assistant

The community integration *CTC EcoZenith* reads the same registers. An order from outside lasts five minutes in the heat pump, so the hub repeats it every two minutes; when the hub is gone the heat pump goes back to its own settings. That saves the memory of the heat pump too. Change settings with care: a heat pump answers slowly, and small steps are best.
