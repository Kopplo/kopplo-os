# Venstar

**In Home Assistant:** [Venstar](https://www.home-assistant.io/integrations/venstar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Humidity (%), State, Fan running, Temperature outside (°C), Change the air filter.

**You can change:** Mode (Off, Heat, Cool, Automatic), Heat to (1.7 to 37.2 °C), Cool to (1.7 to 37.2 °C), Fan always on (on and off), Away (on and off), Schedule (on and off).

**An idea:** Cool with solar power, and turn it down when nobody is at home.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In the thermostat's menu, switch on **Wi-Fi, Local API**. Give the thermostat a fixed address in the router. A login set for the local interface is not supported yet, since the thermostat then wants an encrypted connection of its own; leave it off.

## Compared with Home Assistant

The same as in Home Assistant for homes: temperatures, humidity, mode, fan, away, schedule, the outdoor sensor and the reminder for the filter. Hours of running per stage and the limits for drying and moistening are left out. Temperatures are shown in °C also when the thermostat uses °F.
