# SolarEdge

**In Home Assistant:** [SolarEdge](https://www.home-assistant.io/integrations/solaredge/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Power to the house (W), Power from the grid (W), Power from the battery (W), Battery (%), Solar energy today (kWh), Solar energy in total (kWh).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need the site ID and an API key, from *Admin, Site access* on the monitoring site. The installer must sometimes switch it on.

## Compared with Home Assistant

The same cloud service as Home Assistant's *SolarEdge* integration, which allows 300 questions a day. For values every few seconds, use *SunSpec*, which asks the inverter itself at home.
