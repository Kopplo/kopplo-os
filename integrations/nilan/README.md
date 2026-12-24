# Nilan

**In Home Assistant:** [nilan](https://github.com/veista/nilan), from the community  
**Tried on a real device:** not yet

## Before you start

Newer units with CTS602 HMI 350T have a network socket and Modbus TCP. Older ones have RS485: connect it to an adapter for the network, speed 19200, even parity. The unit's bus number is 30 from the factory.

## Compared with Home Assistant

The community integration *Nilan* reads the same registers and changes what it shows after the model. The heat pump part (GEO and AIR) and the settings for air quality are left out.
