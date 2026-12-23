# Alfen Eve

## Before you start

The charger needs the licence *Active load balancing*. Turn it on in Alfen's service program, choose *Energy Management System* as the source, and set the validity time (TCP/IP EMS) to 300 seconds. The first socket has number 1, the second number 2.

## Compared with Home Assistant

Home Assistant has no own integration; the community has one that reads the charger's web page. The status is the letter of the standard: A no car, B connected, C charging, E and F fault. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. The charger forgets an order after its validity time and goes back to its safe current, so the hub repeats it every 25 seconds. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
