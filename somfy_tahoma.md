**In Home Assistant:** [Overkiz](https://www.home-assistant.io/integrations/overkiz/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Somfy TaHoma and Connexoon boxes at home.

## Prerequisites

Works with TaHoma, TaHoma switch and Connexoon. In the TaHoma app, open the menu of the box, tap the version number seven times to switch on **Developer mode**, and then make a token under Developer mode. Copy it here. Opening garage doors, gates and locks is not allowed until you switch it on in the settings of this integration.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **Temperature** (°C)

**Binary sensors**

- **Closed**
- **Open**: on when open

**Switches**

- **On**

**Numbers**

- **Open**: 0 to 100 %
- **Tilt**: 0 to 100 %
- **Brightness**: 0 to 100 %

**Buttons**

- **Open**
- **Close**
- **Stop**
- **Favourite position**

## Differences from Home Assistant

The same local connection as Home Assistant's Overkiz integration, for the common devices. Left out are the cloud with Atlantic Cozytouch, Hitachi and others, alarms, heating by Somfy, and devices with the older radio RTS that do not tell where they are: for those only the buttons work, and only if the box reports a state.
