**In Home Assistant:** [Victron GX](https://www.home-assistant.io/integrations/victron_gx/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Victron systems with a Cerbo GX, Venus GX or Ekrano over Modbus TCP.

## Prerequisites

Turn on *Settings → Services → Modbus TCP* on the GX device. The number is 100.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power, phase 1 to 3** (W)
- **Solar power on the grid side, phase 1 to 3** (W)
- **House, phase 1 to 3** (W)
- **Power from the grid, phase 1 to 3** (W)
- **Battery voltage** (V)
- **Power from the battery** (W)
- **Battery** (%)
- **Solar power from the chargers** (W)
- **Power from the grid** (W)
- **Power to the house** (W)
- **Solar power** (W)

**Numbers**

- **Power to keep from the grid**: -10000 to 10000 W
- **Keep in the battery**: 0 to 100 %

## Differences from Home Assistant

Home Assistant's *Victron GX* integrations use MQTT or the same Modbus registers. The totals of the system are the same; the details of each device are not shown. The two ESS settings can be changed.
