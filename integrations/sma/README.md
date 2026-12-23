# SMA

## Before you start

Turn on the Modbus TCP server in the inverter's own web page: *Device parameters → External communication → Modbus → TCP server*. The number of the inverter is usually 3.

## Compared with Home Assistant

Home Assistant's *SMA Solar* integration logs in to the inverter's web page. This one uses Modbus, which needs no password and also works beside other programs. The values have the same meaning. Reading only. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
