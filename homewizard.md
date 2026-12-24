**In Home Assistant:** [HomeWizard](https://www.home-assistant.io/integrations/homewizard/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Prerequisites

Switch on *Local API* for each device in the HomeWizard app.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power** (W)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Highest power this month** (W)
- **Power, phase 1** (W)
- **Current, phase 1** (A)
- **Voltage, phase 1** (V)

**Switches**

- **Socket on**
- **Locked on**

**Numbers**

- **Status light**: 0 to 100 %

## Differences from Home Assistant

The same local interface (version 1) as Home Assistant's *HomeWizard* integration: the P1, kWh and water meters and the energy socket with its lamp and lock, and how full a battery is when the device tells it over version 1. The newer, encrypted version 2 is left out.
