**In Home Assistant:** [Adax](https://www.home-assistant.io/integrations/adax/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

In the Adax Wi-Fi app, choose Account, then **Remote user client API** and **Add credential**. The app shows a password once: copy it here. The account ID stands on the same account page. Adax takes at most one question every half minute, so a change is seen after about 30 seconds.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Energy** (kWh). It counts up, for the use of a day or a month.

**Switches**

- **Heating**

**Numbers**

- **Set temperature**: 5 to 35 °C

## Differences from Home Assistant

The same as Home Assistant's connection through the cloud: rooms with temperature, set temperature, heating on or off, and energy. Home Assistant can also reach some heaters at home, after a pairing over Bluetooth; that is left out here.
