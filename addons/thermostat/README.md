# Thermostat

**In Home Assistant:** [Generic Thermostat](https://www.home-assistant.io/integrations/generic_thermostat/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature now (°C), Heating.

**You can change:** Thermostat on (on and off), Wanted temperature (5 to 35 °C), Away (on and off).

**An idea:** Cool with solar power, and turn it down when nobody is at home.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need a temperature and something to turn on and off. A heater of more than 2 kW needs a relay made for it, and a heater must have its own protection against overheating: this add-on is a comfort, not a safety device. For one more room, press **Add another** on its card.

## Compared with Home Assistant

The same way of working: wanted temperature, allowed difference, shortest time on or off, away. When the sensor is silent for ten minutes the heater is turned off, which Home Assistant does not do by itself. Presets other than away, and heating and cooling at once, are left out.
