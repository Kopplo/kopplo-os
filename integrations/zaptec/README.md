# Zaptec

**In Home Assistant:** [zaptec](https://github.com/custom-components/zaptec), from the community  
**Tried on a real device:** not yet

## Before you start

Use the e-mail and the password of the Zaptec app. The account must own the charger or be allowed to service it.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Zaptec EV charger* uses the same cloud service and has more settings and diagnostic values. This one has status, power, energy, and control of whether charging is allowed and the highest and lowest current. Zaptec asks not to change the current more often than every 15 minutes. A Zaptec Go or Pro can also speak OCPP: then the integration *OCPP charger* works without the cloud.
