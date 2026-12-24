**In Home Assistant:** [Peblar](https://www.home-assistant.io/integrations/peblar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Peblar Home and Business chargers over Modbus.

## Prerequisites

The charger needs firmware 1.6 or later. Turn on Modbus TCP in its web page, with permission to read and write.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Power, phase 1 to 3** (W)
- **Charging power** (W)
- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Status**

**Numbers**

- **Highest current**: 0 to 32 A

## Differences from Home Assistant

Home Assistant's *Peblar Rocksolid EV Chargers* integration uses the charger's REST API; this one uses Modbus and has the same main values. Restarting the charger and its updates are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands.
