# KEBA KeContact

## Before you start

Turn on Modbus TCP: for the P30 with the switch DSW1.3 inside the charger, for the P40 in its settings page.

## Compared with Home Assistant

The integration *KEBA Charging Station* uses KEBA's UDP protocol. This one uses Modbus TCP and shows the same values. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. Starting with an RFID card and the text on the display are left out. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
