# Growatt

**In Home Assistant:** [Growatt](https://www.home-assistant.io/integrations/growatt_server/)  
**Tried on a real device:** not yet

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The usual speed is 9600 and the number of the inverter 1.

## Compared with Home Assistant

Home Assistant's own *Growatt* integration asks Growatt's cloud every five minutes. This one asks the inverter itself, as the community integrations over Modbus do, so it works without the internet. It reads only; the battery's timetable is not changed.
