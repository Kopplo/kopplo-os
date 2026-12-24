# LG ThinQ

**In Home Assistant:** [LG ThinQ](https://www.home-assistant.io/integrations/lg_thinq/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** In contact, State, Remote control allowed, Number of washes, Time left (min), Temperature (°C), Humidity (%), Total pollution, PM10 (µg/m³), PM2.5 (µg/m³), PM1 (µg/m³), Used time, Filter lifetime.

**You can change:** Rotate up down (on and off), Rotate left right (on and off), Set temperature (18 to 30 °C), Mode (Air clean, Cool, Air dry), Monitoring enabled (On working, Always), Fan (Low, Mid, High, Auto), On (on and off), Power save enabled (on and off), Set humidity (30 to 70 %).

**An idea:** Get a message when the machine is ready.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Sign in at connect-pat.lgthinq.com with your LG account and make a personal access token. Tick the boxes for viewing the devices, their state, and controlling them.

## Compared with Home Assistant

Built on LG's own open service, as Home Assistant's *LG ThinQ*. Each appliance tells LG what it can do, and that is what you see here. Home Assistant gets changes at once and shows energy use; here the hub asks every minute. Ovens, hobs and timers are only read, for safety.
