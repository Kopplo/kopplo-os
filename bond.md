**In Home Assistant:** [Bond](https://www.home-assistant.io/integrations/bond/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Bond Bridge and Smart by Bond.

## Prerequisites

The token stands in the Bond Home app, in the settings of the bridge under Advanced Settings. Bond only sends to most things and does not hear back, so what is shown is what it believes: it is wrong after the old remote has been used.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Switches**

- **On**
- **Lamp**

**Numbers**

- **Speed**: 1 to 6
- **Brightness**: 1 to 100 %
- **Open**: 0 to 100 %
- **Flame**: 1 to 100 %

**Selects**

- **Direction**: Forward, Reverse

**Buttons**

- **Stop**
- **Open**
- **Close**
- **Preset**

## Differences from Home Assistant

Fans, lamps, shades, fireplaces and generic devices, as in Home Assistant. New devices are found after a restart of the integration. Left out are groups, tilting, up and down lamps on their own, telling Bond that it is wrong, and news over UDP (it is asked every half minute instead).
