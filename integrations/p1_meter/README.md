# P1 meter (DSMR)

**In Home Assistant:** [DSMR Smart Meter](https://www.home-assistant.io/integrations/dsmr/)  
**Tried on a real device:** not yet

## Before you start

1. Open the P1 or HAN port at your grid company, if it is closed. In Sweden and the Netherlands the port sends DSMR texts.
2. You need a reader that passes the texts on over the network as they are, for example a serial adapter with ser2net or an ESPHome stream server.

## Compared with Home Assistant

The same texts as Home Assistant's *DSMR Smart Meter* integration reads, over the network only and not from a USB cable. The values follow the hub's signs: plus at the grid is buying. Norwegian and Danish meters send another format (binary, sometimes encrypted), which is not covered; use a reader that speaks MQTT or ESPHome.
