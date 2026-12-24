# OCPP charger

**In Home Assistant:** [ocpp](https://github.com/lbbrhzn/ocpp), from the community  
**Compared with:** version 0.11.2 (`a272e46`)  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Energy (kWh), Power (W), Current L1 (A), Voltage L1 (V), Car battery (%).

**You can change:** Charging (on and off), Current limit (6 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Write the hub's address, as the integration shows it, in the charger's settings as OCPP server or central system: `ws://address-of-the-hub:9000`.
2. A charger has only one such server. The maker's own cloud functions, or a payment service, stop while it is connected here.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *OCPP* does the same, with OCPP 1.6 and also 2.0.1. This one speaks 1.6: state, power, energy, current and voltage of each phase, start, stop and current limit. Reservations, timetables and firmware updates are left out. *Current limit* is the number an automation sets to follow the solar power or a cheap price.
