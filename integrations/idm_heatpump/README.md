# iDM heat pumps

## Before you start

Turn on Modbus TCP in the Navigator, under *Building management system*, and allow writing if you want to control.

## Compared with Home Assistant

The community integration *iDM heat pump* reads the same registers. Zones, cooling circuits and more than one heating circuit are left out. *Solar surplus* tells the heat pump how much sun is left over; an automation can set it from your solar integration. Change settings with care: a heat pump answers slowly, and small steps are best. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
