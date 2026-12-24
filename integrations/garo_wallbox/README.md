# Garo Wallbox

**In Home Assistant:** [garo_wallbox](https://github.com/sockless-coding/garo_wallbox), from the community  
**Tried on a real device:** not yet

## Before you start

The wallbox must be connected to the home network, by cable or Wi-Fi. With firmware before 1.3 write the address with the port, such as `192.168.1.50:2222`. The newer Garo Entity uses OCPP instead: take the integration *OCPP charger*.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Garo Wallbox* uses the same interface and also has the load balancing, the lock of the cable and the timetable. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. The wallbox remembers the limit in its timetable, which the hub overwrites with one for the whole day.
