**In Home Assistant:** [systemair](https://github.com/AN3Orik/systemair), from the community  
**Compared with:** version 1.0.37 (`03b100d`)  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Prerequisites

1. For VTR, VSR and VTC units with the access module (IAM) or a Modbus gateway on the home network.
2. Give it a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Set temperature** (°C)
- **Humidity in the extract air** (%)
- **Mode**
- **Supply fan** (%)
- **Extract fan** (%)
- **Heat recovery** (%)
- **Days until the filter change** (d)

**Binary sensors**

- **Alarm**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Systemair* reads the same registers and can also change the mode, the fan and the temperature. This one is reading only for now.
