**In Home Assistant:** [IoTaWatt](https://www.home-assistant.io/integrations/iotawatt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

IoTaWatt energy monitor.

## Prerequisites

Give each circuit a name with letters and digits in the IoTaWatt's settings. A login on the IoTaWatt has to be off.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Main: power** (W)
- **Heat pump: power** (W)
- **Main: energy today** (kWh)
- **Heat pump: energy today** (kWh)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *IoTaWatt* integration uses the same questions. Voltage and frequency are left out.
