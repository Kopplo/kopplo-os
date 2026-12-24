**In Home Assistant:** [dantherm](https://github.com/Tvalley71/dantherm), from the community  
**Compared with:** the version of December 2026 (`7c7b6d5`)  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Dantherm HCV and HCH, Pluggit and Bosch Vent ventilation units over Modbus.

## Prerequisites

The unit needs a network cable. Modbus TCP is on from the start. Only one program at a time can talk to the unit.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Supply fan** (rpm)
- **Extract fan** (rpm)
- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **Room** (°C)
- **Humidity** (%)
- **Bypass**
- **VOC** (ppm)
- **Status**
- **Alarm number**
- **Days to a new filter** (d)

**Numbers**

- **Fan step**: 0 to 4

**Selects**

- **Mode**: Automatic, Manual, Week program

## Differences from Home Assistant

The community integration *Dantherm* reads the same registers. Boost, the week program and accessories (HAC) are left out. The fan step works when the mode is Manual.
