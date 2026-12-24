# Victron GX

**In Home Assistant:** [Victron GX](https://www.home-assistant.io/integrations/victron_gx/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power, phase 1 to 3 (W), House, phase 1 to 3 (W), Power from the grid, phase 1 to 3 (W), Battery voltage (V), Power from the battery (W), Battery (%), Solar power from the chargers (W), Power from the grid (W), Power to the house (W), Solar power (W).

**You can change:** Power to keep from the grid (-10000 to 10000 W), Keep in the battery (0 to 100 %).

**An idea:** Charge the battery in the cheap hours and use it in the expensive ones.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Turn on *Settings → Services → Modbus TCP* on the GX device. The number is 100.

## Compared with Home Assistant

Home Assistant's *Victron GX* integrations use MQTT or the same Modbus registers. The totals of the system are the same; the details of each device are not shown. The two ESS settings can be changed.
