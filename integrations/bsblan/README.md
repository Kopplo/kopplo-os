# BSB-Lan (Brötje, Elco, Siemens)

**In Home Assistant:** [BSB-LAN](https://www.home-assistant.io/integrations/bsblan/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Room temperature (°C), State, Outside temperature (°C), Boiler temperature (°C), Flow temperature (°C), Hot water (°C), Energy in total (kWh).

**You can change:** Set temperature (8 to 28 °C), Mode (Automatic, Comfort, Reduced, Protection), Set hot water (30 to 65 °C), Hot water (on and off).

**An idea:** Heat the water when electricity is cheapest, and lower the heating while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need a BSB-LAN adapter on the controller's bus: github.com/fredlcore/BSB-LAN. In its settings, allow writing (*write access: standard*), otherwise it can only be read.

## Compared with Home Assistant

The same main values and controls as Home Assistant's *BSB-LAN*. Time programmes and cooling are not here.
