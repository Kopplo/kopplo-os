**In Home Assistant:** [ha-goecharger-api2](https://github.com/marq24/ha-goecharger-api2), from the community  
**Compared with:** version 2026.11.3 (`f62d723`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Car charger from go-e, read directly over the home network.

## Prerequisites

Switch on *Local HTTP API v2* in the go-e app, under Internet, Advanced settings.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Charger status**
- **Charging power** (W)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Charging current, phase 1 to 3** (A)

**Binary sensors**

- **Allowed to charge**

**Numbers**

- **Current limit**: 6 to 32 A

**Selects**

- **Charging mode**: Automatic, Stopped, Charge

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *go-eCharger API2* uses the same interface and has nearly every setting of the charger. This one has what automations need. *Current limit* is the number an automation sets to follow the solar power or a cheap price.
