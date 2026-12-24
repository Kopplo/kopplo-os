**In Home Assistant:** [Integral](https://www.home-assistant.io/integrations/integration/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

Choose a value in W or kW that is read often. The result is an estimate: the more often the power is read, the better. If the device has a meter of its own, use that.

## Supported functionality

**Sensors**

- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Today** (kWh)

## Differences from Home Assistant

The same as Home Assistant's *Integral* with the trapezoidal way and kWh. Other units and ways are left out.
