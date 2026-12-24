**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Prerequisites

Turn on Modbus TCP in the controller's web page and set the release of the charging point to *Modbus*. A station with several outlets has one number for each.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Energy this time** (kWh)
- **Status**

**Switches**

- **Charging allowed**

**Numbers**

- **Charging current**: 6 to 32 A

## Differences from Home Assistant

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. The status is the letter of the standard: A no car, B connected, C charging, E and F fault.
