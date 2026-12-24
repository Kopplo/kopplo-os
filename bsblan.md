**In Home Assistant:** [BSB-LAN](https://www.home-assistant.io/integrations/bsblan/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Heating controllers with a BSB-LAN adapter, such as Brötje, Elco, Baxi and Atlantic with Siemens inside.

## Prerequisites

You need a BSB-LAN adapter on the controller's bus: github.com/fredlcore/BSB-LAN. In its settings, allow writing (*write access: standard*), otherwise it can only be read.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Room temperature** (°C)
- **State**
- **Outside temperature** (°C)
- **Boiler temperature** (°C)
- **Flow temperature** (°C)
- **Hot water** (°C)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.

**Switches**

- **Hot water**

**Numbers**

- **Set temperature**: 8 to 28 °C
- **Set hot water**: 30 to 65 °C

**Selects**

- **Mode**: Automatic, Comfort, Reduced, Protection

## Differences from Home Assistant

The same main values and controls as Home Assistant's *BSB-LAN*. Time programmes and cooling are not here.
