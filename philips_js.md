**In Home Assistant:** [Philips TV](https://www.home-assistant.io/integrations/philips_js/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Philips TVs with the open JointSpace interface.

## Prerequisites

For TVs that answer at `http://ADDRESS:1925/6/system` without a login; try 5 or 1 for older ones. A TV that is fully off does not answer. To wake it, the integration *Wake on LAN* may help.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Source**

**Switches**

- **On**
- **Muted**

**Numbers**

- **Volume**: 0 to 100 %

**Buttons**

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**
- **Home**
- **Back**
- **OK**
- **Watch TV**

## Differences from Home Assistant

Volume, power and buttons as there. TVs with Android from 2016 and later want to be paired with a code over an encrypted connection; that, channels and Ambilight are left out.
