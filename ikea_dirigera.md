**In Home Assistant:** [dirigera_platform](https://github.com/sanjoyg/dirigera_platform), from the community  
**Compared with:** the version of December 2026 (`3743cc6`)  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Everything on IKEA's DIRIGERA hub.

## Prerequisites

Add the integration with the address of the hub. When the status asks for it, press the round button under the DIRIGERA hub once. The hub then gives a key, which is kept.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Temperature** (°C)
- **Humidity** (%)
- **PM2.5** (µg/m³)
- **VOC index**
- **Battery** (%)

**Binary sensors**

- **Open**: on when open
- **Change the filter**: on when something is wrong

**Switches**

- **Light**
- **On**

**Numbers**

- **Brightness**: 1 to 100 %
- **Colour temperature**: 2202 to 4000 K
- **Closed**: 0 to 100 %

**Selects**

- **Fan**: Off, Low, Medium, High, Automatic

## Differences from Home Assistant

Home Assistant has no own integration for DIRIGERA; people use the community's *dirigera_platform*, HomeKit or Matter. This one asks the same local API as the community's. Colours, scenes and remote controls are left out. The older TRÅDFRI gateway speaks another protocol and is not covered.
