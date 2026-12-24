**In Home Assistant:** [TechnoVE](https://www.home-assistant.io/integrations/technove/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

TechnoVE charging stations.

## Prerequisites

Nothing needs to be switched on in the station.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Power** (W)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Current** (A)
- **Voltage in** (V)
- **Voltage out** (V)
- **Signal** (dBm)

**Binary sensors**

- **Protecting the car's battery**
- **Shares power with another**
- **Conflict in the sharing**: on when something is wrong

**Switches**

- **Charge by itself**
- **Charge**

**Numbers**

- **Highest current**: 8 to 32 A

## Differences from Home Assistant

The same values, automatic charging, start and stop, and the highest current.
