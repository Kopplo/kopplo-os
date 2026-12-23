# SolaX

## Before you start

Turn on Modbus TCP in the inverter or its communication module, and give it a fixed address in your router. The Pocket LAN and Wi-Fi dongles of the third generation answer on port 502; otherwise use an RS485 adapter.

## Compared with Home Assistant

Home Assistant's *SolaX Power* integration reads the dongle's own web page and shows the same values. The community's *SolaX Modbus* uses these registers and can change much more. Reading only here. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
