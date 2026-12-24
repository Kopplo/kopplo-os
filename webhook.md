**In Home Assistant:** [Webhook](https://www.home-assistant.io/integrations/webhook/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, changes come at once

## Prerequisites

1. Add the integration, then copy its address into the device or script that shall call it.
2. The address is a secret: who has it can send values.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Air humidity**
- **Calls**
- **Note**
- **Battery** (%)

**Binary sensors**

- **Door**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Webhook* trigger starts an automation. Here a call becomes values, such as `{"temperature": 21.5}` or `?door=1`, which automations and the history then use like any other value.
