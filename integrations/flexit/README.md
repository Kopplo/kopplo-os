# Flexit

**In Home Assistant:** [Flexit](https://www.home-assistant.io/integrations/flexit/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Filter used (h), Supply air (°C), Outdoor air (°C), Cooling (%), Heat recovery (%), Heating (%), Change the filter, Heater allowed, Fan speed now.

**You can change:** Temperature (10 to 30 °C), Fan speed (Off, Low, Medium, High).

**An idea:** Air more when the humidity or the carbon dioxide rises, and less while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The unit needs the Modbus card CI66 (Flexit SL4 R, UNI 2, UNI 3 and others from that time). Connect its RS485 to an adapter for the network: speed 56000 from the factory, bus number 21 is common.

## Compared with Home Assistant

The same registers and values as Home Assistant's *Flexit* integration. Newer units (Nordic) speak BACnet, which this hub does not have.
