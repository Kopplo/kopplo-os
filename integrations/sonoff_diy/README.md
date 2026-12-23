# Sonoff in DIY mode

## Before you start

Put the Sonoff in DIY mode: hold its button for 5 seconds so that the light blinks, hold it 5 seconds more, connect to its Wi-Fi *ITEAD-...* and give it yours. A Sonoff in DIY mode leaves the eWeLink app.

## Compared with Home Assistant

Home Assistant has no own integration. The community's *SonoffLAN* also reaches devices that stay in eWeLink; this one is for the maker's own DIY mode, which needs neither cloud nor keys. Sonoffs with Tasmota or ESPHome use the integrations *Tasmota* and *ESPHome*, and those with Zigbee need a bridge, see *MQTT*. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
