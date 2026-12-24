**In Home Assistant:** [zaptec](https://github.com/custom-components/zaptec), from the community  
**Compared with:** version 0.8.8 (`d289c14`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** Internet, read now and then

## Prerequisites

Use the e-mail and the password of the Zaptec app. The account must own the charger or be allowed to service it.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Charger status**
- **Charging power** (W)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Allowed current** (A)
- **Charging current, phase 1 to 3** (A)
- **Voltage, phase 1 to 3** (V)

**Binary sensors**

- **Charger online**: on while connected

**Switches**

- **Charging allowed**

**Numbers**

- **Highest current**: 0 to 32 A
- **Lowest current**: 0 to 32 A

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Zaptec EV charger* uses the same cloud service and has more settings and diagnostic values. This one has status, power, energy, and control of whether charging is allowed and the highest and lowest current. Zaptec asks not to change the current more often than every 15 minutes. A Zaptec Go or Pro can also speak OCPP: then the integration *OCPP charger* works without the cloud.
