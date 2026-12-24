# tado

**In Home Assistant:** [Tado](https://www.home-assistant.io/integrations/tado/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Humidity (%), Heating (%), Open window, In contact.

**You can change:** Set temperature (5 to 25 °C), Mode (Schedule, On, Off), Home or away (Home, Away).

**An idea:** Lower the heating in the expensive hours, or while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

After installing, the integration shows an address and a code. Open the address, sign in to tado and approve. That is done once.

tado allows only about a hundred questions a day without its subscription, so the rooms are read every quarter of an hour. With the subscription (Auto-Assist) you can read more often.

## Compared with Home Assistant

The same rooms and controls as Home Assistant's *tado*, for tado X as well, which Home Assistant leaves to Matter. Not here: phones that are at home, the offset of a thermostat, and tado's own meter readings.
