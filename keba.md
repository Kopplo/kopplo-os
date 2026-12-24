**In Home Assistant:** [Keba Charging Station](https://www.home-assistant.io/integrations/keba/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

KEBA KeContact P30 and P40 over Modbus.

## Prerequisites

Turn on Modbus TCP: for the P30 with the switch DSW1.3 inside the charger, for the P40 in its settings page.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Cable**
- **Current, phase 1 to 3** (A)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Voltage, phase 1 to 3** (V)
- **Energy this time** (kWh)

**Numbers**

- **Highest current**: 0 to 32 A

## Differences from Home Assistant

The integration *KEBA Charging Station* uses KEBA's UDP protocol. This one uses Modbus TCP and shows the same values. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. Starting with an RFID card and the text on the display are left out.
