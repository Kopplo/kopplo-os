**In Home Assistant:** [RainMachine](https://www.home-assistant.io/integrations/rainmachine/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** At home, read now and then

## Supported devices

RainMachine sprinkler controllers.

## Prerequisites

Use the password of the RainMachine's own page. The hub finds the controller by itself. It is asked directly at home, not through RainMachine's cloud.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Landscaping, time left** (min)
- **Flower Box, time left** (min)

**Binary sensors**

- **Held back by rain delay**
- **Held back by frost**
- **Rain sensor**: on when it is wet

**Switches**

- **Landscaping**
- **Flower Box**

**Numbers**

- **Rain delay**: 0 to 7 d

**Buttons**

- **Stop all watering**
- **Run Morning**

## Differences from Home Assistant

Home Assistant's *RainMachine* also has switches that turn programs and zones off for good, the flow meter, frost protection settings and updates of its firmware.
