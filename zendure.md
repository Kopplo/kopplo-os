**In Home Assistant:** [zendure-ha](https://github.com/zendure/zendure-ha), from the community  
**Compared with:** version 1.0.0 (`0b7b848`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Zendure SolarFlow 800, 1600 and 2400 with batteries, over the home network.

## Prerequisites

The local interface is off in newer firmware until you add a HEMS in the Zendure app and leave it again. The older Hub 1200, Hub 2000 and Ace speak MQTT instead.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Battery** (%)
- **Power to the house** (W)
- **Power from the grid to the battery** (W)
- **Solar power, input 1 to 2** (W)
- **Status**
- **Power from the battery** (W)

**Numbers**

- **Highest power to the house**: 0 to 2400 W
- **Highest power from the grid**: 0 to 2400 W
- **Charge to**: 70 to 100 %
- **Keep at least**: 0 to 50 %

**Selects**

- **Mode**: Charge from the grid, Give to the house

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Zendure* uses the same interface and Zendure's cloud. The device remembers every limit in its memory, so do not change them every few seconds.
