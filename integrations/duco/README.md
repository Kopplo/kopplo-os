# Duco

**In Home Assistant:** [Duco](https://www.home-assistant.io/integrations/duco/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Humidity (%), Air quality by humidity (%), Flow (%), Time left (min), Carbon dioxide (ppm), Air quality by CO2 (%), Outdoor air (°C), Supply air (°C), Extract air (°C), Exhaust air (°C), Days left for the filter (d).

**You can change:** Runs (Automatic, Away, Low, Medium, High, Low for a while, Medium for a while, High for a while).

**An idea:** Air more when the humidity or the carbon dioxide rises, and less while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The box needs Duco's *Connectivity Board 2.0* and must be on the home network. No password is needed. The board counts how often it is written to and refuses after a few hundred times a day, so let automations change it only when needed.

## Compared with Home Assistant

The same local service as Home Assistant's *Duco*.
