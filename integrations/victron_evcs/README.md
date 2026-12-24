# Victron EV Charging Station

**In Home Assistant:** [hass-victron](https://github.com/sfstar/hass-victron), from the community  
**Tried on a real device:** not yet

## Before you start

In the charger's own page, turn on Modbus TCP and write the hub's address in the list of allowed addresses.

## Compared with Home Assistant

Home Assistant reaches this charger through *Victron GX* when it is connected to a GX device; this one asks the charger itself. With a GX device in the house the integration *Victron* is the better one. The current can be set in the mode *Manual*.
