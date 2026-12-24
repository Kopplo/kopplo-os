# Sonoff in DIY mode

**In Home Assistant:** [SonoffLAN](https://github.com/AlexxIT/SonoffLAN), from the community  
**Compared with:** version 3.13.3 (`5f376c2`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Wi-Fi signal (dBm).

**You can change:** On (on and off), Outlet 1 to 2 (on and off).

**An idea:** Turn things on by time, price or another value.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Put the Sonoff in DIY mode: hold its button for 5 seconds so that the light blinks, hold it 5 seconds more, connect to its Wi-Fi *ITEAD-...* and give it yours. A Sonoff in DIY mode leaves the eWeLink app.

## Compared with Home Assistant

Home Assistant has no own integration. The community's *SonoffLAN* also reaches devices that stay in eWeLink; this one is for the maker's own DIY mode, which needs neither cloud nor keys. Sonoffs with Tasmota or ESPHome use the integrations *Tasmota* and *ESPHome*, and those with Zigbee need a bridge, see *MQTT*.
