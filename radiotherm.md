**In Home Assistant:** [Radio Thermostat](https://www.home-assistant.io/integrations/radiotherm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

Thermostats from Radio Thermostat and 3M, such as CT30, CT50 and CT80.

## Prerequisites

The thermostat needs its Wi-Fi module. It is slow: do not read more often than every 30 seconds.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Doing**

**Binary sensors**

- **Fan runs**: on while it runs

**Switches**

- **Hold the temperature**

**Numbers**

- **Wanted temperature**: 5 to 32 °C

**Selects**

- **Mode**: Off, Heat, Cool, Auto
- **Fan**: Auto, Circulate, On

## Differences from Home Assistant

The same values and control. The weekly programme and the clock are left out; the thermostat keeps its own.
