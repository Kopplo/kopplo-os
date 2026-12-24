# Tasmota

**In Home Assistant:** [Tasmota](https://www.home-assistant.io/integrations/tasmota/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature DS18B20 (°C), Power (W), Voltage (V), Energy today (kWh), Energy in total (kWh).

**You can change:** Switch (on and off).

**An idea:** Turn things on by time, price or another value.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Write the addresses of the devices, with commas between them, and their password if they have one.

## Compared with Home Assistant

Home Assistant's *Tasmota* integration needs an MQTT broker. This one asks the devices straight over HTTP, so no broker is needed; it asks at intervals. Switches, power and the common sensors are covered. Dimmers, colours and blinds are left out: with a broker, use *MQTT*.
