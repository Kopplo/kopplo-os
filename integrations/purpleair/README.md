# PurpleAir

**In Home Assistant:** [PurpleAir](https://www.home-assistant.io/integrations/purpleair/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Particles PM1 (µg/m³), Particles PM2.5 (µg/m³), Particles PM10 (µg/m³), Air quality index (US), Temperature (°C), Humidity (%), Dew point (°C), Air pressure (hPa), Signal (dBm).

It only reads; nothing can be changed.

**An idea:** Prepare the heating for the cold, or air when the air outside is good.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The sensor must be on your own network. Give it a fixed address in the router.

## Compared with Home Assistant

Home Assistant's *PurpleAir* asks PurpleAir's paid service about any sensor in the world. This one asks your own sensor directly, for free. The sensor's own warmth makes its temperature a few degrees too high.
