# Easee

**In Home Assistant:** [easee_hass](https://github.com/nordicopen/easee_hass), from the community  
**Tried on a real device:** charger with Equalizer, in an earlier version of Kopplo OS

## Before you start

1. Use the e-mail or phone number and the password of the Easee app.
2. An Equalizer is found by itself.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Easee EV Charger* uses the same cloud service and has many more settings and diagnostic values. This one has what automations need: whether charging is allowed, the highest current, smart charging, the cable lock, and the current of the house from the Equalizer. Easee chargers can also speak OCPP: then the integration *OCPP charger* works without the cloud.
