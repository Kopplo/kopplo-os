# KNX

**In Home Assistant:** [KNX](https://www.home-assistant.io/integrations/knx/)  
**Tried on a real device:** not yet

## Before you start

1. You need a KNX IP interface or router. An interface has few places, and the hub takes one.
2. Have the list of group addresses from ETS at hand. KNX Secure is not supported.

## Compared with Home Assistant

The same tunnelling as Home Assistant's *KNX* integration, but the group addresses are written in one line instead of YAML. The common kinds are covered: switch, dim, percent, blind, temperatures, meters. Climate as one device, scenes, colours, exposing the hub's values to the bus and KNX Secure are left out.
