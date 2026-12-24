**In Home Assistant:** [Mold Indicator](https://www.home-assistant.io/integrations/mold_indicator/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** On the hub, worked out there

## Prerequisites

You need a temperature and a humidity from the same room. The insulation is a guess: 0.7 is a common value for a corner in an older house, and 0.9 for a new one. For one more room, press **Add another** on its card.

## Supported functionality

**Sensors**

- **Dew point** (°C)
- **Water in the air** (g/m³)
- **Feels like** (°C)
- **Humidity at the coldest spot** (%)

**Binary sensors**

- **Risk of mould**: on when something is wrong

**Texts**

- **Air**

## Differences from Home Assistant

Home Assistant's *Mold Indicator* gives the humidity at the coldest spot, which is here too, with a way to set it up without measuring. The dew point, the water in the air and how it feels are known from the community's *Thermal Comfort*.
