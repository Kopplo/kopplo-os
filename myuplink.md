**In Home Assistant:** [myUplink](https://www.home-assistant.io/integrations/myuplink/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

1. Make an application at dev.myuplink.com; the callback address can be anything. Copy its client identifier and secret.
2. Control needs a subscription at some makers, for example NIBE's *Premium Manage*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Current outd temp (BT1)** (°C)
- **Hot water top (BT7)** (°C)
- **Hot water charging (BT6)** (°C)
- **Status compressor**
- **Degree minutes**
- **Fan mode** (%)

**Binary sensors**

- **Alarm**: on when something is wrong
- **Connected to myUplink**: on while connected

**Switches**

- **Temporary lux**

**Numbers**

- **Heating offset climate system 1**: -10 to 10
- **Room sensor set point value**: 5 to 30 °C

**Selects**

- **Hot water demand**: Small, Medium, Large

## Differences from Home Assistant

The same cloud service as Home Assistant's *myUplink* integration. Home Assistant shows every point the heat pump has, often hundreds; this one picks those that matter in daily life. A NIBE S-series pump is better read at home, with the integration *NIBE S series*.
