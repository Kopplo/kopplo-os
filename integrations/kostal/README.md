# Kostal Plenticore

**In Home Assistant:** [Kostal Plenticore Solar Inverter](https://www.home-assistant.io/integrations/kostal_plenticore/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Power from the solar strings (W), House, from the battery (W), House, from the grid (W), House, from the sun (W), Power from the inverter (W), Power from the grid (W), Solar energy in total (kWh), Solar energy today (kWh), Battery (%), Power from the battery (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on Modbus in the inverter's own web page under *Settings → Modbus / SunSpec (TCP)*, with byte order *little-endian (CDAB)*, which is the default. The number of the inverter is 71 and the port 1502; write the address with the port, such as 192.168.1.50:1502.

## Compared with Home Assistant

Home Assistant's *Kostal Plenticore* integration logs in to the inverter's web page and can change the battery's reserve. This one uses Modbus without a password and reads only.
