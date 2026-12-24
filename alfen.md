**In Home Assistant:** [alfen_wallbox](https://github.com/leeyuentuen/alfen_wallbox), from the community  
**Compared with:** version 3.0.0 (`02d35d5`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Alfen Eve chargers over Modbus.

## Prerequisites

The charger needs the licence *Active load balancing*. Turn it on in Alfen's service program, choose *Energy Management System* as the source, and set the validity time (TCP/IP EMS) to 300 seconds. The first socket has number 1, the second number 2.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Status**

**Numbers**

- **Highest current**: 0 to 32 A

## Differences from Home Assistant

Home Assistant has no own integration; the community has one that reads the charger's web page. The status is the letter of the standard: A no car, B connected, C charging, E and F fault. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. The charger forgets an order after its validity time and goes back to its safe current, so the hub repeats it every 25 seconds.
