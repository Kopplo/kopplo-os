**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, read now and then

## Prerequisites

1. You need an MQTT broker, such as Mosquitto, on a computer, a NAS or in the router. The hub is not a broker itself.
2. In Zigbee2MQTT, switch on the Home Assistant integration in its settings, so that it announces the devices.
3. With many devices, choose which to bring in with the words in the settings: every value takes memory.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Battery** (%)
- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Soil** (%)
- **Away**
- **State**

**Binary sensors**

- **Door**: on when open

**Switches**

- **Switch**
- **Light**
- **Fan**

**Numbers**

- **Countdown**: 0 to 43200 s
- **Light brightness**: 1 to 100 %
- **Cover position**: 0 to 100 %
- **Set to**: 5 to 30 °C
- **Fan speed**: 1 to 100 %

**Selects**

- **Power outage memory**: on, off, restore
- **Cover**: Open, Close, Stop
- **Mode**: Off, Heat
- **Lock**: Lock, Unlock

**Buttons**

- **Water now**

## Differences from Home Assistant

The same discovery as Home Assistant's *MQTT* integration, so what announces itself there does so here: sensors, switches, lights, numbers, selects, buttons, locks, covers and climate. Templates in Jinja are understood in their common forms only. Cameras, vacuum cleaners, alarm panels and devices written by hand in YAML are left out.
