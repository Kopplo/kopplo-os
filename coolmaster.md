**In Home Assistant:** [CoolMasterNet](https://www.home-assistant.io/integrations/coolmaster/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

CoolMasterNet and CoolMasterPro bridges for central air conditioning from Daikin, Mitsubishi, LG, Samsung, Toshiba and others.

## Prerequisites

Switch on the ASCII server in the CoolMaster: `set asciiserver enable`. Give the units names here in the hub.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Fault**

**Binary sensors**

- **Clean the filter**: on when something is wrong

**Switches**

- **On**

**Numbers**

- **Wanted temperature**: 10 to 30 °C

**Selects**

- **Fan**: Low, Med, High, Top, Auto
- **Mode**: Auto, Cool, Dry, Fan, Heat

## Differences from Home Assistant

The same values and controls. Choosing the swing and resetting the filter are left out.
