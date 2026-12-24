# Östberg HERU

**In Home Assistant:** [Modbus](https://www.home-assistant.io/integrations/modbus/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** HERU with IQC

## What you get

**You can read:** Outdoor air (°C), Supply air (°C), Extract air (°C), Exhaust air (°C), After the heat exchanger (°C), Room (°C), Mode, Supply fan (%), Exhaust fan (%), Heat recovery (%), Heating (%), Cooling (%), Days until the filter change (d), Alarm.

**You can change:** Ventilation on (on and off), Overpressure (on and off), Boost (on and off), Away (on and off), Clear the alarms (press), The filter is changed (press), Set temperature (15 to 30 °C).

**An idea:** Air more when the humidity or the carbon dioxide rises, and less while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. For units with IQC control. Connect the unit to the home network and switch on Modbus TCP in its service menu.
2. Give the unit a fixed address in the router.

## Compared with Home Assistant

Home Assistant has no own integration; owners write the registers by hand with *Modbus*. Here the usual ones are ready: temperatures, fans, heat recovery, filter and alarms, and control of temperature, boost, away and overpressure.
