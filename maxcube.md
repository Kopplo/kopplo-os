**In Home Assistant:** [eQ-3 MAX!](https://www.home-assistant.io/integrations/maxcube/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, changes come at once

## Supported devices

The heating system MAX! from eQ-3 through its Cube.

## Prerequisites

Switch on the local network in the MAX! software first. The Cube talks to one program at a time: close the MAX! software and anything else that uses it. MAX! is no longer sold, but works without the internet.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Valve** (%)

**Binary sensors**

- **Low battery**: on when it is low

**Numbers**

- **Wanted temperature**: 4.5 to 30.5 °C

**Selects**

- **Mode**: Automatic, Manual, Boost

## Differences from Home Assistant

The same devices. Boost is started from here too. Vacation with dates and the weekly programme are left out; the thermostats keep their own.
