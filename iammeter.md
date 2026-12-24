**In Home Assistant:** [IamMeter](https://www.home-assistant.io/integrations/iammeter/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

IAMMETER WEM3080 and WEM3080T energy meters.

## Prerequisites

The meter has to be on the home network, with firmware that has the local interface (*monitorjson*).

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Power, phase 1 to 3** (W)
- **Energy bought, phase 1 to 3** (kWh). It counts up, for the use of a day or a month.
- **Energy sold, phase 1 to 3** (kWh). It counts up, for the use of a day or a month.
- **Power from the grid** (W)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *IamMeter* integration reads the same values.
