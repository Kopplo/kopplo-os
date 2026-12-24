**In Home Assistant:** [Daikin AC](https://www.home-assistant.io/integrations/daikin/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Air heat pumps from Daikin with the older Wi-Fi adapter (BRP069 and similar with firmware 1.x).

## Prerequisites

1. For the older Wi-Fi adapters BRP069A and BRP069B with firmware 1.x. Newer adapters with firmware 2.8 or later, and those that only work with the Onecta app, have another interface and are not covered.
2. Give the adapter a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Indoor temperature** (°C)
- **Outdoor temperature** (°C)
- **Compressor** (Hz)

**Switches**

- **On**

**Numbers**

- **Set temperature**: 10 to 32 °C

**Selects**

- **Mode**: Automatic, Heating, Cooling, Drying, Fan
- **Fan**: Automatic, Silent, 1, 2, 3, 4, 5

## Differences from Home Assistant

The same local interface as Home Assistant's *Daikin* integration uses for these adapters: on and off, mode, temperature and fan. The special modes (Powerful, Econo, streamer), adapters with a password and zones are left out.
