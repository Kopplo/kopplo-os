# Peblar

## Before you start

The charger needs firmware 1.6 or later. Turn on Modbus TCP in its web page, with permission to read and write.

## Compared with Home Assistant

Home Assistant's *Peblar Rocksolid EV Chargers* integration uses the charger's REST API; this one uses Modbus and has the same main values. Restarting the charger and its updates are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
