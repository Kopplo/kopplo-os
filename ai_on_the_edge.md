**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Water  
**Reached:** At home, read now and then

## Supported devices

Reads an old water, gas or electricity meter with a small camera and the open project AI-on-the-edge-device.

## Prerequisites

The camera has to be set up and read the numbers right on its own page first (github.com/jomjol/AI-on-the-edge-device). Give it a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Meter reading** (m³)
- **Change per minute** (m³/min)

**Binary sensors**

- **Read well**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

In Home Assistant the camera is usually connected through MQTT and announces itself. With a broker at home the integration *MQTT* does the same here; this one needs none.
