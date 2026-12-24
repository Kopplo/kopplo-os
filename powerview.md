**In Home Assistant:** [Hunter Douglas PowerView](https://www.home-assistant.io/integrations/hunterdouglas_powerview/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

PowerView blinds and shades from Hunter Douglas and Luxaflex, through their hub at home.

## Prerequisites

The hub is set up with the PowerView app, and must be on the same network. Choose which kind of hub it is: the third generation is called gateway. Asking for positions does not wake the shades, so the hub tells what it last knew.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery**

**Numbers**

- **Open**: 0 to 100 %
- **Tilt**: 0 to 100 %

**Buttons**

- **Stop**
- **Close Lounge Room**
- **Close Bed 4**

## Differences from Home Assistant

The same as in Home Assistant: position, second rail, tilt, battery and scenes. The first generation is read like the second. Left out are calibration, jogging, favourites and the signal of each shade.
