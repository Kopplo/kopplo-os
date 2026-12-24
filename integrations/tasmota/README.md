# Tasmota

**In Home Assistant:** [Tasmota](https://www.home-assistant.io/integrations/tasmota/)  
**Tried on a real device:** not yet

## Before you start

Write the addresses of the devices, with commas between them, and their password if they have one.

## Compared with Home Assistant

Home Assistant's *Tasmota* integration needs an MQTT broker. This one asks the devices straight over HTTP, so no broker is needed; it asks at intervals. Switches, power and the common sensors are covered. Dimmers, colours and blinds are left out: with a broker, use *MQTT*.
