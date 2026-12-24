**In Home Assistant:** [NRGkick](https://www.home-assistant.io/integrations/nrgkick/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

The NRGkick charging cable (second generation).

## Prerequisites

In the NRGkick app: *Extended, Local API*, switch on JSON, and the login if you want one. Give it a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Power** (W)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Current** (A)
- **Current L1** (A)
- **Current L2** (A)
- **Current L3** (A)
- **Voltage L1** (V)
- **Voltage L2** (V)
- **Voltage L3** (V)
- **Temperature of the box** (°C)

**Switches**

- **Charge**

**Numbers**

- **Charge with at most**: 6 to 32 A
- **Stop after, 0 is never**: 0 to 100 kWh

**Selects**

- **Phases**: 1, 2, 3

## Differences from Home Assistant

The same service and controls as Home Assistant's *NRGkick*, which has more values such as the mobile network and each connector's temperature.
