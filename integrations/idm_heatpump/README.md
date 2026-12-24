# iDM heat pumps

**In Home Assistant:** [hacs-idm-heatpump](https://github.com/kodebach/hacs-idm-heatpump), from the community  
**Compared with:** the version of December 2026 (`3a12450`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Outdoor (°C), Fault number, Heat storage (°C), Hot water, bottom (°C), Hot water, top (°C), Supply line (°C), Return (°C), Heat source in (°C), Heat source out (°C), Heating circuit A (°C), Room (°C), Heat power (W), Power (W), Heat in total (kWh).

**You can change:** Solar surplus for the heat pump (0 to 20 kW), Mode (Standby, Automatic, Away, Holiday, Only hot water, Only heating and cooling), Hot water, wanted (35 to 60 °C), Room temperature, circuit A (15 to 30 °C).

**An idea:** Heat the water when electricity is cheapest, and lower the heating while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus TCP in the Navigator, under *Building management system*, and allow writing if you want to control.

## Compared with Home Assistant

The community integration *iDM heat pump* reads the same registers. Zones, cooling circuits and more than one heating circuit are left out. *Solar surplus* tells the heat pump how much sun is left over; an automation can set it from your solar integration. Change settings with care: a heat pump answers slowly, and small steps are best.
