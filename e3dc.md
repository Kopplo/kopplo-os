**In Home Assistant:** [hacs-e3dc](https://github.com/torbennehmer/hacs-e3dc), from the community  
**Compared with:** version 4.0.0 (`5e805e2`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

E3/DC home power stations over Modbus.

## Prerequisites

Turn on Modbus in the power station under *Functions*, *Modbus* with the protocol *E3/DC* (simple mode), and TCP.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Power from the battery** (W)
- **Power to the house** (W)
- **Power from the grid** (W)
- **Solar power, other inverters** (W)
- **Battery** (%)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *E3DC* uses E3/DC's RSCP protocol with login and can also change the settings. This one reads only.
