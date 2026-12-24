# OCPP charger

**In Home Assistant:** [ocpp](https://github.com/lbbrhzn/ocpp), from the community  
**Tried on a real device:** not yet

## Before you start

1. Write the hub's address, as the integration shows it, in the charger's settings as OCPP server or central system: `ws://address-of-the-hub:9000`.
2. A charger has only one such server. The maker's own cloud functions, or a payment service, stop while it is connected here.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *OCPP* does the same, with OCPP 1.6 and also 2.0.1. This one speaks 1.6: state, power, energy, current and voltage of each phase, start, stop and current limit. Reservations, timetables and firmware updates are left out. *Current limit* is the number an automation sets to follow the solar power or a cheap price.
