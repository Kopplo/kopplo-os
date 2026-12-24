**In Home Assistant:** [hass-opensprinkler](https://github.com/vinteo/hass-opensprinkler), from the community  
**Compared with:** version 2.2.4 (`99d95e9`)  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** At home, read now and then

## Supported devices

OpenSprinkler.

## Prerequisites

Use the same password as on OpenSprinkler's own page (`opendoor` when it is new). The hub finds it by itself when it announces itself, otherwise look up its address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Binary sensors**

- **Rain sensor**: on when it is wet

**Switches**

- **Watering allowed**
- **Front lawn**
- **Hedge**

**Numbers**

- **Rain delay**: 0 to 168 h
- **Water level**: 0 to 250 %

**Buttons**

- **Stop all watering**
- **Run Lawn**

## Differences from Home Assistant

The community integration also shows each station's next start, the use of water and current, and can turn single stations and programs off for good. That is done here on OpenSprinkler's own page.
