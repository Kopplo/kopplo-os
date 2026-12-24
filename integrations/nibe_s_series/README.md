# NIBE S series

**In Home Assistant:** [Nibe Heat Pump](https://www.home-assistant.io/integrations/nibe_heatpump/)  
**Tried on a real device:** not yet

## Before you start

1. For pumps with a touch screen and network, such as S1155, S1255, S320, S325, S735, S2125 with VVM S320, or SMO S40.
2. Switch on Modbus TCP in the pump: menu **7.5.9 Modbus TCP/IP**.
3. Give the pump a fixed address in the router.
4. The older F series (F750, F1245 and others) has no network port for this. It needs an RS485 connection through an ESPHome device, or the integration *myUplink*.

## Compared with Home Assistant

Home Assistant's *Nibe Heat Pump* integration reads the same registers, and also the F series through a gateway. There you choose among all registers of the model; here the usual ones are ready: temperatures, compressor, degree minutes, power and alarms, and control of the curve, its offset, room temperature, hot water and operating mode.
