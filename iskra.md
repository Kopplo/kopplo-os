**In Home Assistant:** [iskra](https://www.home-assistant.io/integrations/iskra/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

Iskra energy meters and smart gateways on the home network.

## Prerequisites

In the device's own page, switch on the REST API under its settings. For a smart gateway with several meters, write the number of the meter, counted from 0; add the integration's settings again for another.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power L1** (W)
- **Voltage L1** (V)
- **Current L1** (A)
- **Power factor L1**
- **Power** (W)
- **Frequency** (Hz)
- **Energy from the grid 1** (kWh)
- **Energy to the grid 2** (kWh)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same REST service as Home Assistant's *Iskra*, for the smart gateway SG and meters with a built-in network. That one also reads over Modbus.
