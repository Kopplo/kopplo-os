# MQTT

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Tried on a real device:** not yet

## Before you start

1. You need an MQTT broker, such as Mosquitto, on a computer, a NAS or in the router. The hub is not a broker itself.
2. In Zigbee2MQTT, switch on the Home Assistant integration in its settings, so that it announces the devices.
3. With many devices, choose which to bring in with the words in the settings: every value takes memory.

## Compared with Home Assistant

The same discovery as Home Assistant's *MQTT* integration, so what announces itself there does so here: sensors, switches, lights, numbers, selects, buttons, locks, covers and climate. Templates in Jinja are understood in their common forms only. Cameras, vacuum cleaners, alarm panels and devices written by hand in YAML are left out.
