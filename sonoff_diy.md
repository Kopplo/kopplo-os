**In Home Assistant:** [SonoffLAN](https://github.com/AlexxIT/SonoffLAN), from the community  
**Compared with:** version 3.13.3 (`5f376c2`)  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Sonoff switches and dimmers in DIY mode, over the home network without a cloud.

## Prerequisites

Put the Sonoff in DIY mode: hold its button for 5 seconds so that the light blinks, hold it 5 seconds more, connect to its Wi-Fi *ITEAD-...* and give it yours. A Sonoff in DIY mode leaves the eWeLink app.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Wi-Fi signal** (dBm)

**Switches**

- **On**
- **Outlet 1 to 2**

## Differences from Home Assistant

Home Assistant has no own integration. The community's *SonoffLAN* also reaches devices that stay in eWeLink; this one is for the maker's own DIY mode, which needs neither cloud nor keys. Sonoffs with Tasmota or ESPHome use the integrations *Tasmota* and *ESPHome*, and those with Zigbee need a bridge, see *MQTT*.
