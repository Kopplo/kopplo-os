**In Home Assistant:** [V2C](https://www.home-assistant.io/integrations/v2c/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

V2C Trydan charger over the home network.

## Prerequisites

The charger has to be on the home network. Nothing to turn on.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Charging power** (W)
- **Energy this time** (kWh)
- **Charging time** (s)
- **Power to the house** (W)
- **Solar power** (W)
- **Battery power** (W)

**Switches**

- **Pause**
- **Lock**
- **Follow the timer**
- **Follow the house**
- **Pause following the house**

**Numbers**

- **Charging current**: 6 to 32 A
- **Lowest current**: 6 to 32 A
- **Highest current**: 6 to 32 A

## Differences from Home Assistant

Home Assistant's *V2C* integration uses the same addresses. The brightness of the lamps and the mode of the phases are left out.
