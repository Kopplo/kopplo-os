# Thermia Genesis

**In Home Assistant:** [thermiagenesis](https://github.com/JanJoh/thermiagenesis), from the community  
**Compared with:** version 1.3.2 (`bf955a8`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Compressor speed (rpm), Brine in (°C), Brine out (°C), Supply line (°C), Outdoor (°C), Hot water, top (°C), Hot water, lower (°C), Hot water (°C), Buffer tank (°C), Compressor (%), Room (°C), Alarm, class A, Alarm, class B, From the house (°C), To the house (°C), Compressor running time (h), Electricity for heating today (kWh), Heat for heating today (kWh), Electricity for hot water today (kWh), Heat for hot water today (kWh).

**You can change:** Comfort wheel (10 to 30 °C), Hot water starts at (30 to 60 °C), Hot water stops at (35 to 65 °C), Hot water allowed (on and off), Heating allowed (on and off).

**An idea:** Heat the water when electricity is cheapest, and lower the heating while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on the BMS connection in the heat pump's service menu and choose Modbus TCP. The heat pump needs a network cable.

## Compared with Home Assistant

The community integration *Thermia Genesis* reads the same registers. Heat pumps with *Thermia Online* that lack Modbus are not covered. Extra mixing valves, pool and gear limits are left out. Change settings with care: a heat pump answers slowly, and small steps are best.
