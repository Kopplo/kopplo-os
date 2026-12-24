**In Home Assistant:** [Intergas gateway](https://www.home-assistant.io/integrations/incomfort/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Intergas boilers with an InComfort LAN2RF gateway.

## Prerequisites

Find the gateway in your router. Newer ones ask for the user name *admin* and the password on the label.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Flow temperature** (°C)
- **Hot water** (°C)
- **Water pressure** (bar)
- **State**
- **Room temperature** (°C)

**Binary sensors**

- **Fault**: on when something is wrong
- **Burns**: on while it runs
- **Pump**: on while it runs
- **Hot water runs**: on while it runs

**Numbers**

- **Set temperature**: 5 to 30 °C

## Differences from Home Assistant

The same service and controls as Home Assistant's *Intergas gateway*, for the first boiler.
