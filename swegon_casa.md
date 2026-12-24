**In Home Assistant:** [swegon_modbus](https://github.com/majorfrog/swegon_modbus), from the community  
**Compared with:** version 0.0.4 (`1bd6508`)  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Swegon CASA ventilation units with Smart control over Modbus.

## Prerequisites

The unit needs Swegon's Modbus accessory (RS485). Connect it to an adapter for the network: speed 38400, no parity, 1 stop bit from the factory; the bus number is set in the user panel.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **Room** (°C)
- **CO2** (ppm)
- **Humidity** (%)
- **Status**
- **Supply fan** (%)
- **Extract fan** (%)

**Binary sensors**

- **Change the filter**
- **Alarm**

**Switches**

- **Travelling mode**
- **Fireplace**

**Numbers**

- **Temperature**: 13 to 25 °C

**Selects**

- **Mode**: Stopped, Away, Home, Boost, Travelling

## Differences from Home Assistant

There are community projects for the same registers but no integration in Home Assistant itself. The automatic functions for humidity and CO2 are set on the unit's panel.
