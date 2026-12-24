**In Home Assistant:** [IOmeter](https://www.home-assistant.io/integrations/iometer/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

IOmeter, the reader for German electricity meters.

## Prerequisites

The bridge and the reading head are set up with IOmeter's app. The electricity company gives a PIN for the meter; without it many meters show only the total energy and not the power. Give the bridge a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy bought, tariff 1 to 2** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Power** (W)
- **Power, phase 1 to 3** (W)
- **Battery of the reading head** (%)

**Binary sensors**

- **Reading head in contact**: on while connected
- **Reading head sits on the meter**
- **PIN of the meter entered**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same values as in Home Assistant: energy bought and sold, with the two tariffs, power for all and each phase, battery and contact of the reading head. `grid` is minus when electricity is sold.
