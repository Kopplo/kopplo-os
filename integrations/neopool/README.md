# NeoPool (Hayward, Sugar Valley)

**In Home Assistant:** [NeoPool](https://www.home-assistant.io/integrations/neopool/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Electrolysis (%), PH, Redox (mV), Chlorine (ppm), Conductivity (%), Water temperature (°C), Voltage of the cell (V), Mode of the filtration, Filtration runs, Hours of the cell (h).

**You can change:** Filtration, by hand (on and off).

**An idea:** Leave out the watering when rain is on its way, or send the mower home.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The control needs an adapter from RS485 to the network on its connector *WIFI* or *EXTERN*, 19200 bits a second, one stop bit, number 1. An adapter that passes on the bytes as they are also works: turn on that setting.

## Compared with Home Assistant

The same registers as Home Assistant's *NeoPool*, which has many more: set points, the timers, the relays, light and every alarm. The switch here only works while the filtration is in the mode *By hand*; the mode is chosen on the control itself. A chlorine or conductivity of 0 usually means that there is no such probe.
