**In Home Assistant:** [Tesla Powerwall](https://www.home-assistant.io/integrations/powerwall/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

The Powerwall through its gateway on the home network.

## Prerequisites

The password is the last five characters of the one on the gateway's label, or the one you chose. Give the gateway a fixed address in the router. A Powerwall 3 answers only when the hub is on the gateway's own network.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery power, plus is discharging** (W)
- **Power used at home** (W)
- **Solar power** (W)
- **Grid, plus is buying** (W)
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Energy from the grid** (kWh)
- **Energy to the grid** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Energy used at home** (kWh). It counts up, for the use of a day or a month.
- **Battery** (%)

**Binary sensors**

- **The grid is there**: on when there is power

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same local values as Home Assistant's *Tesla Powerwall*. Going off the grid by a switch is left out on purpose. Settings such as the reserve are changed in Tesla's app.
