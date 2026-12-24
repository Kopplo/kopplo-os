# Peblar

**In Home Assistant:** [Peblar](https://www.home-assistant.io/integrations/peblar/)  
**Tried on a real device:** not yet

## Before you start

The charger needs firmware 1.6 or later. Turn on Modbus TCP in its web page, with permission to read and write.

## Compared with Home Assistant

Home Assistant's *Peblar Rocksolid EV Chargers* integration uses the charger's REST API; this one uses Modbus and has the same main values. Restarting the charger and its updates are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands.
