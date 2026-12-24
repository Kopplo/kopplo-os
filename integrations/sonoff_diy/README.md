# Sonoff in DIY mode

**In Home Assistant:** [SonoffLAN](https://github.com/AlexxIT/SonoffLAN), from the community  
**Tried on a real device:** not yet

## Before you start

Put the Sonoff in DIY mode: hold its button for 5 seconds so that the light blinks, hold it 5 seconds more, connect to its Wi-Fi *ITEAD-...* and give it yours. A Sonoff in DIY mode leaves the eWeLink app.

## Compared with Home Assistant

Home Assistant has no own integration. The community's *SonoffLAN* also reaches devices that stay in eWeLink; this one is for the maker's own DIY mode, which needs neither cloud nor keys. Sonoffs with Tasmota or ESPHome use the integrations *Tasmota* and *ESPHome*, and those with Zigbee need a bridge, see *MQTT*.
