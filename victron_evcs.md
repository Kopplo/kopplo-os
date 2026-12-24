**In Home Assistant:** [hass-victron](https://github.com/sfstar/hass-victron), from the community  
**Compared with:** the version of December 2026 (`32fb345`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Victron's EV Charging Station over Modbus.

## Prerequisites

In the charger's own page, turn on Modbus TCP and write the hub's address in the list of allowed addresses.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power, phase 1 to 3** (W)
- **Charging power** (W)
- **Status**

**Switches**

- **Charge**

**Numbers**

- **Charging current**: 6 to 32 A

**Selects**

- **Mode**: Manual, Automatic, Scheduled

## Differences from Home Assistant

Home Assistant reaches this charger through *Victron GX* when it is connected to a GX device; this one asks the charger itself. With a GX device in the house the integration *Victron* is the better one. The current can be set in the mode *Manual*.
