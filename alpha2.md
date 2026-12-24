**In Home Assistant:** [Möhlenhoff Alpha 2](https://www.home-assistant.io/integrations/moehlenhoff_alpha2/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Möhlenhoff Alpha 2 floor heating, also sold as Jaga, Hora and others.

## Prerequisites

The base must be connected with a network cable; the version with network is called EZR or Alpha IP with Ethernet. It has no password at home, so keep it away from the internet. Cooling can only be changed when the base is set up for heating and cooling.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Valve open** (%)

**Binary sensors**

- **Battery low**: on when it is low

**Switches**

- **Cooling**

**Numbers**

- **Set temperature**: 5 to 30 °C

**Selects**

- **Mode**: Automatic, Day, Night

## Differences from Home Assistant

The same as in Home Assistant: rooms with set temperature and mode, valves, batteries of the room units and the switch for cooling. Setting the clock of the base is left out, since it takes the time from the internet.
