# Heidelberg and Amperfied

## Before you start

The Energy Control has RS485: connect it to an adapter for the network and give the charger a bus number with its switches; speed 19200, even parity. The Amperfied connect.home has a network socket and the number 255.

## Compared with Home Assistant

Home Assistant has no own integration; the community reads the same registers. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. The charger stops when nobody asks it for 15 seconds after it has been set so, which is why the hub reads every 10 seconds. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
