# Kostal Plenticore

## Before you start

Turn on Modbus in the inverter's own web page under *Settings → Modbus / SunSpec (TCP)*, with byte order *little-endian (CDAB)*, which is the default. The number of the inverter is 71 and the port 1502; write the address with the port, such as 192.168.1.50:1502.

## Compared with Home Assistant

Home Assistant's *Kostal Plenticore* integration logs in to the inverter's web page and can change the battery's reserve. This one uses Modbus without a password and reads only. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
