**In Home Assistant:** [easee_hass](https://github.com/nordicopen/easee_hass), from the community  
**Compared with:** version 2026.11.0 (`293856d`)  
**Tried on a real device:** charger with Equalizer, in an earlier version of Kopplo OS  
**Category:** Car chargers  
**Reached:** Internet, read now and then

## Prerequisites

1. Use the e-mail or phone number and the password of the Easee app.
2. An Equalizer is found by itself.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Charger status**
- **Charging power** (W)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Allowed current** (A)
- **What limits the charging**
- **Charging current, phase 1 to 3** (A)
- **Power from the grid (minus: sold)** (W)
- **Bought from the grid in total** (kWh). It counts up, for the use of a day or a month.
- **Sold to the grid in total** (kWh). It counts up, for the use of a day or a month.
- **House current, phase 1 to 3** (A)

**Binary sensors**

- **Charger online**: on while connected

**Switches**

- **Charging allowed**
- **Smart charging**
- **Cable always locked**
- **Charger in use**

**Numbers**

- **Highest current**: 0 to 32 A

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Easee EV Charger* uses the same cloud service and has many more settings and diagnostic values. This one has what automations need: whether charging is allowed, the highest current, smart charging, the cable lock, and the current of the house from the Equalizer. Easee chargers can also speak OCPP: then the integration *OCPP charger* works without the cloud.
