**In Home Assistant:** [PVOutput](https://www.home-assistant.io/integrations/pvoutput/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** Internet, read now and then

## Prerequisites

At pvoutput.org: *Settings*, switch on the API access and copy the key; the system ID is on the same page. An address allows sixty questions an hour.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Solar energy today** (kWh)
- **Power used** (W)
- **Energy used today** (kWh). It counts up, for the use of a day or a month.
- **Temperature** (°C)
- **Voltage** (V)
- **Last report**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same as Home Assistant's *PVOutput*. Sending your own output there is not made yet.
