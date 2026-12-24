# MQTT

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Battery (%), Door, Power (W), Energy (kWh), State, Soil (%), Away.

**You can change:** Switch (on and off), Countdown (0 to 43200 s), Power outage memory (on, off, restore), Light (on and off), Light brightness (1 to 100 %), Cover (Open, Close, Stop), Cover position (0 to 100 %), Set to (5 to 30 °C), Mode (Off, Heat), Lock (Lock, Unlock), Fan (on and off), Fan speed (1 to 100 %), Water now (press).

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. You need an MQTT broker, such as Mosquitto, on a computer, a NAS or in the router. The hub is not a broker itself.
2. In Zigbee2MQTT, switch on the Home Assistant integration in its settings, so that it announces the devices.
3. With many devices, choose which to bring in with the words in the settings: every value takes memory.

## Compared with Home Assistant

The same discovery as Home Assistant's *MQTT* integration, so what announces itself there does so here: sensors, switches, lights, numbers, selects, buttons, locks, covers and climate. Templates in Jinja are understood in their common forms only. Cameras, vacuum cleaners, alarm panels and devices written by hand in YAML are left out.
