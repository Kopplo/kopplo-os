**In Home Assistant:** [garo_wallbox](https://github.com/sockless-coding/garo_wallbox), from the community  
**Compared with:** version 2026.9.0 (`8a978d2`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Garo GLB, GLB+ and LS4 wallboxes over the home network.

## Prerequisites

The wallbox must be connected to the home network, by cable or Wi-Fi. With firmware before 1.3 write the address with the port, such as `192.168.1.50:2222`. The newer Garo Entity uses OCPP instead: take the integration *OCPP charger*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Charging power** (W)
- **Charging current** (A)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Temperature** (°C)

**Numbers**

- **Highest current**: 6 to 16 A

**Selects**

- **Mode**: On, Off, Timetable

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Garo Wallbox* uses the same interface and also has the load balancing, the lock of the cable and the timetable. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. The wallbox remembers the limit in its timetable, which the hub overwrites with one for the whole day.
