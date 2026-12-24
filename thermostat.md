**In Home Assistant:** [Generic Thermostat](https://www.home-assistant.io/integrations/generic_thermostat/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** On the hub, worked out there

## Prerequisites

You need a temperature and something to turn on and off. A heater of more than 2 kW needs a relay made for it, and a heater must have its own protection against overheating: this add-on is a comfort, not a safety device. For one more room, press **Add another** on its card.

## Supported functionality

**Sensors**

- **Temperature now** (°C)

**Binary sensors**

- **Heating**: on while it runs

**Switches**

- **Thermostat on**
- **Away**

**Numbers**

- **Wanted temperature**: 5 to 35 °C

## Differences from Home Assistant

The same way of working: wanted temperature, allowed difference, shortest time on or off, away. When the sensor is silent for ten minutes the heater is turned off, which Home Assistant does not do by itself. Presets other than away, and heating and cooling at once, are left out.
