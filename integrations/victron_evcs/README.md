# Victron EV Charging Station

## Before you start

In the charger's own page, turn on Modbus TCP and write the hub's address in the list of allowed addresses.

## Compared with Home Assistant

Home Assistant reaches this charger through *Victron GX* when it is connected to a GX device; this one asks the charger itself. With a GX device in the house the integration *Victron* is the better one. The current can be set in the mode *Manual*. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
