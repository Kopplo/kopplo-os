**In Home Assistant:** [Danfoss Air](https://www.home-assistant.io/integrations/danfoss_air/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Danfoss Air ventilation with the CCM.

## Prerequisites

The ventilation needs the Air CCM, the control unit that connects it to the home network. The step works in manual mode.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outside air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **Room** (°C)
- **Humidity** (%)
- **Filter left** (%)
- **Battery of the remote** (%)
- **Supply fan** (rpm)
- **Exhaust fan** (rpm)

**Binary sensors**

- **Away**

**Switches**

- **Boost**
- **Bypass**
- **Bypass by itself**

**Numbers**

- **Fan step**: 1 to 10

**Selects**

- **Mode**: Demand, Program, Manual

## Differences from Home Assistant

The same values and switches.
