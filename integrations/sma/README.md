# SMA

**In Home Assistant:** [SMA Solar](https://www.home-assistant.io/integrations/sma/)  
**Tried on a real device:** not yet

## Before you start

Turn on the Modbus TCP server in the inverter's own web page: *Device parameters → External communication → Modbus → TCP server*. The number of the inverter is usually 3.

## Compared with Home Assistant

Home Assistant's *SMA Solar* integration logs in to the inverter's web page. This one uses Modbus, which needs no password and also works beside other programs. The values have the same meaning. Reading only.
