# GoodWe

**In Home Assistant:** [GoodWe Inverter](https://www.home-assistant.io/integrations/goodwe/)  
**Tried on a real device:** not yet

## Before you start

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. The LAN module answers on port 502. The number of the inverter is usually 247. The Wi-Fi module without Modbus TCP speaks UDP on port 8899 and does not work here.

## Compared with Home Assistant

Home Assistant's *GoodWe* integration uses the UDP protocol of the Wi-Fi module and can also change the operating mode. This one uses Modbus TCP and reads only.
