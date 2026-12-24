**In Home Assistant:** [Atag](https://www.home-assistant.io/integrations/atag/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

The thermostat Atag One and its boiler.

## Prerequisites

The thermostat and the hub must be on the same network. The first time the thermostat asks if the hub may come in: press *Yes* on its screen.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Room temperature** (°C)
- **Outside temperature** (°C)
- **Outside, mean** (°C)
- **Hot water** (°C)
- **Flow temperature** (°C)
- **Return temperature** (°C)
- **Water pressure** (bar)
- **Burning hours** (h)
- **Flame** (%)
- **Controlled by**

**Binary sensors**

- **Burner**: on while it runs
- **Heating**: on while it runs
- **Making hot water**: on while it runs

**Numbers**

- **Wanted temperature**: 4 to 27 °C
- **Wanted hot water**: 40 to 65 °C

**Selects**

- **Mode**: Manual, Automatic, Extend, Fireplace

## Differences from Home Assistant

The same values, heating and hot water. Vacation is shown but is started on the thermostat, since it needs dates.
