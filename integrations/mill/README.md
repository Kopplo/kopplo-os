# Mill heaters

**In Home Assistant:** [Mill](https://www.home-assistant.io/integrations/mill/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Power (W), Heats at (%).

**You can change:** Wanted temperature (5 to 35 °C), Mode (On, Weekly program, The heater's own, Off).

**An idea:** Lower the heating in the expensive hours, or while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Only heaters of the third generation have a connection at home. In the Mill app, open the heater's settings and turn on *Local API*, then look up its address there. Add this integration once for each heater.

## Compared with Home Assistant

The same local connection as in Home Assistant's *Mill* integration. Heaters of the first and second generation go only through Mill's cloud, which this one does not use. Calibration and limits are left out.
