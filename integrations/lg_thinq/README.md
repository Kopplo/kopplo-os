# LG ThinQ

**In Home Assistant:** [LG ThinQ](https://www.home-assistant.io/integrations/lg_thinq/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** In contact, Number of washes, Remote control allowed, State, Time left (min), Used time, Filter lifetime, Temperature (°C), Humidity (%), Total pollution, PM1 (µg/m³), PM10 (µg/m³), PM2.5 (µg/m³).

**You can change:** Rotate left right (on and off), Rotate up down (on and off), Mode (Air clean, Cool, Air dry), Fan (Low, Mid, High, Auto), Power save enabled (on and off), On (on and off), Set temperature (18 to 30 °C), Monitoring enabled (On working, Always), Set humidity (30 to 70 %).

**An idea:** Get a message when the machine is ready.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Sign in at connect-pat.lgthinq.com with your LG account and make a personal access token. Tick the boxes for viewing the devices, their state, and controlling them.

## Compared with Home Assistant

Built on LG's own open service, as Home Assistant's *LG ThinQ*. Each appliance tells LG what it can do, and that is what you see here. Home Assistant gets changes at once and shows energy use; here the hub asks every minute. Ovens, hobs and timers are only read, for safety.
