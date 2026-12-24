**In Home Assistant:** [KNX](https://www.home-assistant.io/integrations/knx/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, read now and then

## Prerequisites

1. You need a KNX IP interface or router. An interface has few places, and the hub takes one.
2. Have the list of group addresses from ETS at hand. KNX Secure is not supported.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Bedroom** (°C)
- **Boiler** (W)
- **Boiler energy** (kWh). It counts up, for the use of a day or a month.
- **Terrace** (lx)

**Binary sensors**

- **Doorbell**

**Switches**

- **Kitchen**

**Numbers**

- **Hall**: 0 to 100 %
- **Bedroom target**: 5 to 35 °C

**Selects**

- **Living room**: Open, Close

## Differences from Home Assistant

The same tunnelling as Home Assistant's *KNX* integration, but the group addresses are written in one line instead of YAML. The common kinds are covered: switch, dim, percent, blind, temperatures, meters. Climate as one device, scenes, colours, exposing the hub's values to the bus and KNX Secure are left out.
