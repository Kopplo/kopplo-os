**In Home Assistant:** [varta_storage](https://github.com/weaseel/varta_storage), from the community  
**Compared with:** the version of December 2026 (`acc0f7c`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

VARTA pulse, element and link batteries over Modbus.

## Prerequisites

The battery answers on port 502 without any setting. Its number is 255.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Power from the battery** (W)
- **Battery** (%)
- **Power from the grid** (W)
- **Solar power** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *VARTA Storage* reads the same registers. Solar power is there only when the battery has a sensor for it. Reading only.
