**In Home Assistant:** [Utility Meter](https://www.home-assistant.io/integrations/utility_meter/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** On the hub, worked out there

## Prerequisites

Choose a value that only counts upwards, such as the energy of a charger or a heat pump. It counts from when it is added, not backwards. For one more meter, press **Add another** on its card.

## Supported functionality

**Sensors**

- **Today** (kWh)
- **Yesterday** (kWh)
- **This week** (kWh)
- **Last week** (kWh)
- **This month** (kWh)
- **Last month** (kWh)
- **This year** (kWh)
- **Last year** (kWh)

## Differences from Home Assistant

The same idea, with all four periods at once. A meter that starts again from zero is handled. Quarters of an hour, tariffs and correcting the number by hand are left out.
