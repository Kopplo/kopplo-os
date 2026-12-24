**In Home Assistant:** [ha-evcc](https://github.com/marq24/ha-evcc), from the community  
**Compared with:** version 2026.12.5 (`3a17eea`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Everything evcc controls.

## Prerequisites

evcc runs on another computer at home. Write its address; the port is 7070 when you leave it out. A password in evcc protects its settings, not these values.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Power from the grid** (W)
- **Power to the house** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Electricity price** (SEK/kWh)
- **Charging power** (W)
- **Energy this time** (kWh)
- **Car**
- **Battery of the car** (%)
- **Range** (km)

**Binary sensors**

- **Car connected**: on when plugged in
- **Charging**: on while it charges

**Numbers**

- **Charge to**: 0 to 100 %
- **Lowest current**: 6 to 32 A
- **Highest current**: 6 to 32 A

**Selects**

- **Mode**: Off, Solar only, Least and solar, Fast

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *evcc intg* uses the same interface and has many more settings.
