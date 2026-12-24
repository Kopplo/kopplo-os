**In Home Assistant:** [deCONZ](https://www.home-assistant.io/integrations/deconz/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, changes come at once

## Supported devices

Zigbee devices of a deCONZ or Phoscon gateway (ConBee, RaspBee).

## Prerequisites

Add the integration, then open Phoscon, **Settings, Gateway, Advanced**, and press **Authenticate app** within a minute. The gateway keeps its own list of devices: new ones are added in Phoscon.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Light** (lx)
- **Battery** (%)
- **Temperature** (°C)
- **Valve** (%)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Humidity** (%)

**Switches**

- **Light**
- **Locked**
- **Child lock**
- **Any light on**

**Numbers**

- **Brightness**: 1 to 100 %
- **Colour of white**: 2000 to 6500 K
- **Position**: 0 to 100 %
- **Wanted temperature**: 5 to 35 °C

**Selects**

- **Mode**: off, auto, heat, cool
- **Scene**: Evening

**Buttons**

- **Stop**

**Texts**

- **Button**

## Differences from Home Assistant

The same devices by the same way, and changes come at once. Buttons show the number of the last press, such as 1002, which an automation can use. Colours, sirens, fans and the alarm panel are left out. Home Assistant also has *ZHA* and *Zigbee2MQTT*; Zigbee2MQTT works with this hub through the MQTT integration.
