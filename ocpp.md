**In Home Assistant:** [ocpp](https://github.com/lbbrhzn/ocpp), from the community  
**Compared with:** version 0.11.2 (`a272e46`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, changes come at once

## Supported devices

Car chargers of many makes that speak OCPP 1.6.

## Prerequisites

1. Write the hub's address, as the integration shows it, in the charger's settings as OCPP server or central system: `ws://address-of-the-hub:9000`.
2. A charger has only one such server. The maker's own cloud functions, or a payment service, stop while it is connected here.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Power** (W)
- **Current L1** (A)
- **Voltage L1** (V)
- **Car battery** (%)

**Switches**

- **Charging**

**Numbers**

- **Current limit**: 6 to 32 A

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *OCPP* does the same, with OCPP 1.6 and also 2.0.1. This one speaks 1.6: state, power, energy, current and voltage of each phase, start, stop and current limit. Reservations, timetables and firmware updates are left out. *Current limit* is the number an automation sets to follow the solar power or a cheap price.
