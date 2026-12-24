**In Home Assistant:** [Indevolt](https://www.home-assistant.io/integrations/indevolt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Indevolt batteries for the balcony and home on the home network.

## Prerequisites

In Indevolt's app: open the battery, *Settings, API*, and switch on the local API. Give the battery a fixed address in the router.

To charge or discharge at will, choose **Steered by the hub** first. To go back, choose **Use your own power**.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **State**
- **Battery power, plus is discharging** (W)
- **Solar power** (W)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Power taken from the socket** (W)
- **Power given to the home** (W)
- **Meter, plus is buying** (W)
- **Size of the battery** (kWh)
- **Charged today** (kWh)
- **Discharged today** (kWh)
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Voltage** (V)

**Switches**

- **May charge from the grid**

**Numbers**

- **With the power**: 50 to 2400 W
- **Charge to**: 10 to 100 %
- **Lowest charge**: 0 to 100 %
- **Highest output**: 0 to 10800 W

**Selects**

- **Works by**: Use your own power, By its schedule, Steered by the hub
- **The battery shall**: Rest, Charge, Discharge

## Differences from Home Assistant

The same local service and orders as Home Assistant's *Indevolt*. That one also shows each battery pack.
