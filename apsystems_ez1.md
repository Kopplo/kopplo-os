**In Home Assistant:** [APsystems](https://www.home-assistant.io/integrations/apsystems/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

APsystems EZ1 microinverter for balcony solar.

## Prerequisites

In the APsystems app, connect directly to the inverter and turn on *Local mode* as *Continuous*. At night the inverter is off and the hub says that it does not answer; that is normal.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Solar power, panel 1 to 2** (W)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.

**Switches**

- **On**

**Numbers**

- **Highest power**: 30 to 960 W

## Differences from Home Assistant

Home Assistant's *APsystems* integration uses the same interface; its alarms are left out.
