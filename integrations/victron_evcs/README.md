# Victron EV Charging Station

**In Home Assistant:** [hass-victron](https://github.com/sfstar/hass-victron), from the community  
**Compared with:** the version of December 2026 (`32fb345`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Power, phase 1 to 3 (W), Charging power (W), Status.

**You can change:** Mode (Manual, Automatic, Scheduled), Charge (on and off), Charging current (6 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In the charger's own page, turn on Modbus TCP and write the hub's address in the list of allowed addresses.

## Compared with Home Assistant

Home Assistant reaches this charger through *Victron GX* when it is connected to a GX device; this one asks the charger itself. With a GX device in the house the integration *Victron* is the better one. The current can be set in the mode *Manual*.
