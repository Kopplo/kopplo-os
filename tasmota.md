**In Home Assistant:** [Tasmota](https://www.home-assistant.io/integrations/tasmota/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Prerequisites

Write the addresses of the devices, with commas between them, and their password if they have one.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power** (W)
- **Voltage** (V)
- **Energy today** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Temperature DS18B20** (°C)

**Switches**

- **Switch**

## Differences from Home Assistant

Home Assistant's *Tasmota* integration needs an MQTT broker. This one asks the devices straight over HTTP, so no broker is needed; it asks at intervals. Switches, power and the common sensors are covered. Dimmers, colours and blinds are left out: with a broker, use *MQTT*.
