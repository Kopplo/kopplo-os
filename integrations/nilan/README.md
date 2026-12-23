# Nilan

## Before you start

Newer units with CTS602 HMI 350T have a network socket and Modbus TCP. Older ones have RS485: connect it to an adapter for the network, speed 19200, even parity. The unit's bus number is 30 from the factory.

## Compared with Home Assistant

The community integration *Nilan* reads the same registers and changes what it shows after the model. The heat pump part (GEO and AIR) and the settings for air quality are left out. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
