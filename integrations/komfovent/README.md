# Komfovent

**In Home Assistant:** [hass-komfovent](https://github.com/lnagel/hass-komfovent), from the community  
**Compared with:** version 0.13.5 (`469ccae`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Active alarms, Supply air (°C), Extract air (°C), Outdoor air (°C), Supply air flow (m³/h), Extract air flow (m³/h), Supply fan (%), Extract fan (%), Electric heater (%), Filter used up (%), Power (W), Heater power (W), Recovered heat (W), Heat recovery (%), Electricity in total (kWh), Recovered in total (kWh).

**You can change:** On (on and off), ECO (on and off), Automatic (on and off), Mode (Away, Normal, Intensive, Boost), Temperature in Normal (5 to 40 °C).

**An idea:** Air more when the humidity or the carbon dioxide rises, and less while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The unit needs a network cable. Modbus TCP is on from the start on port 502.

## Compared with Home Assistant

The community integration *Komfovent* reads the same registers. Panels, air quality settings and the schedule are left out: set them on the unit. The air flow is shown in m³/h, which is the unit's own default.
