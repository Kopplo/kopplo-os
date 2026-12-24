**In Home Assistant:** [YouLess](https://www.home-assistant.io/integrations/youless/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

YouLess LS110 and LS120 energy meters.

## Prerequisites

Works with the LS120 and with an LS110 that has firmware 1.4 or later. A password on the YouLess has to be off.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power from the grid** (W)
- **Energy bought, low tariff** (kWh). It counts up, for the use of a day or a month.
- **Energy bought, normal tariff** (kWh). It counts up, for the use of a day or a month.
- **Energy sold, low tariff** (kWh). It counts up, for the use of a day or a month.
- **Energy sold, normal tariff** (kWh). It counts up, for the use of a day or a month.
- **Gas in total** (m³)
- **Water in total** (m³)
- **Power, extra meter** (W)
- **Energy, extra meter** (kWh)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Power, phase 1 to 3** (W)
- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *YouLess* integration reads the same values.
