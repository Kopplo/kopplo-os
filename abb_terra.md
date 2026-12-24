**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

ABB Terra AC wallboxes over Modbus.

## Prerequisites

In ABB's TerraConfig app: turn on Modbus TCP (or RTU with an adapter) and set the charger as controlled by a local controller.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Current, phase 1 to 3** (A)
- **Voltage, phase 1 to 3** (V)
- **Charging power** (W)
- **Energy this time** (kWh)
- **Current without contact** (A)

**Numbers**

- **Highest current**: 0 to 32 A

## Differences from Home Assistant

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. Without contact the charger goes back to its own fallback current, so the hub repeats the order every 30 seconds.
