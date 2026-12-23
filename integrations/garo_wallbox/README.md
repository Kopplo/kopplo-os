# Garo Wallbox

## Before you start

The wallbox must be connected to the home network, by cable or Wi-Fi. With firmware before 1.3 write the address with the port, such as `192.168.1.50:2222`. The newer Garo Entity uses OCPP instead: take the integration *OCPP charger*.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Garo Wallbox* uses the same interface and also has the load balancing, the lock of the cable and the timetable. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. The wallbox remembers the limit in its timetable, which the hub overwrites with one for the whole day. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
