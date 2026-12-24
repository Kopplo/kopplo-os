# Flexit

**In Home Assistant:** [Flexit](https://www.home-assistant.io/integrations/flexit/)  
**Tried on a real device:** not yet

## Before you start

The unit needs the Modbus card CI66 (Flexit SL4 R, UNI 2, UNI 3 and others from that time). Connect its RS485 to an adapter for the network: speed 56000 from the factory, bus number 21 is common.

## Compared with Home Assistant

The same registers and values as Home Assistant's *Flexit* integration. Newer units (Nordic) speak BACnet, which this hub does not have.
