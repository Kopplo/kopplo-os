# Alfen Eve

**In Home Assistant:** [alfen_wallbox](https://github.com/leeyuentuen/alfen_wallbox), from the community  
**Compared with:** version 3.0.0 (`02d35d5`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Voltage, phase 1 to 3 (V), Current, phase 1 to 3 (A), Charging power (W), Energy in total (kWh), Status.

**You can change:** Highest current (0 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The charger needs the licence *Active load balancing*. Turn it on in Alfen's service program, choose *Energy Management System* as the source, and set the validity time (TCP/IP EMS) to 300 seconds. The first socket has number 1, the second number 2.

## Compared with Home Assistant

Home Assistant has no own integration; the community has one that reads the charger's web page. The status is the letter of the standard: A no car, B connected, C charging, E and F fault. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. The charger forgets an order after its validity time and goes back to its safe current, so the hub repeats it every 25 seconds.
