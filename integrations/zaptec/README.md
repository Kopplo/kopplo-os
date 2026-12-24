# Zaptec

**In Home Assistant:** [zaptec](https://github.com/custom-components/zaptec), from the community  
**Compared with:** version 0.8.8 (`d289c14`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Charger status, Charging power (W), Energy this time (kWh), Energy in total (kWh), Allowed current (A), Charging current, phase 1 to 3 (A), Voltage, phase 1 to 3 (V), Charger online.

**You can change:** Charging allowed (on and off), Highest current (0 to 32 A), Lowest current (0 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Use the e-mail and the password of the Zaptec app. The account must own the charger or be allowed to service it.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Zaptec EV charger* uses the same cloud service and has more settings and diagnostic values. This one has status, power, energy, and control of whether charging is allowed and the highest and lowest current. Zaptec asks not to change the current more often than every 15 minutes. A Zaptec Go or Pro can also speak OCPP: then the integration *OCPP charger* works without the cloud.
