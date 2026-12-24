**In Home Assistant:** [OpenEVSE](https://www.home-assistant.io/integrations/openevse/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

OpenEVSE and Emonevse chargers over the home network.

## Prerequisites

The Wi-Fi module needs firmware 4 or later. Fill in the user name and password only when you have set them in the charger.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Charging current** (A)
- **Mains voltage** (V)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Temperature** (°C)
- **Charging power** (W)

**Binary sensors**

- **Car connected**: on when plugged in

**Switches**

- **Charging allowed**

**Numbers**

- **Highest current**: 6 to 48 A

## Differences from Home Assistant

Home Assistant's *OpenEVSE* integration uses the same interface and has more values of the inner workings. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. What the hub sets counts as a manual change in the charger and stays until the car is unplugged or you clear it in the charger's page.
