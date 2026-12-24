**In Home Assistant:** [Lektrico Charging Station](https://www.home-assistant.io/integrations/lektrico/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Lektri.co 1P7K and 3P22K chargers over the home network.

## Prerequisites

The charger has to be on the home network and open for local control without a login, as it is from the factory.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Charging power** (W)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Temperature** (°C)
- **Current, phase 1 to 3** (A)
- **Voltage, phase 1 to 3** (V)

**Numbers**

- **Highest current**: 0 to 32 A

## Differences from Home Assistant

Home Assistant's *Lektrico* integration uses the same interface and has the load balancer, the lamps and the number of phases as well. *Highest current*: 0 pauses the charging, 6 A is the lowest a car understands.
