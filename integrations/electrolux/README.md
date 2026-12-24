# Electrolux, AEG and Frigidaire

**In Home Assistant:** [Electrolux](https://www.home-assistant.io/integrations/electrolux/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** In contact, State, Temperature (°C), Filter, Clean air, Alerts, Phase, Door, Remote control, Time left (min), Worked in total (h), Number of programs, Water hardness, PM2.5 (µg/m³), State, fridge, Door, fridge, State, freezer, Door, freezer.

**You can change:** Mode (Cool, Eco, Fanonly, Off), Fan (Auto, High, Low, Middle), Set temperature (15.56 to 32.22 °C), Sleep mode (on and off), On (on and off), Child lock (on and off), Sound when done (No sound, Short sound), Fan speed (1 to 3), Lights on it (on and off), Holiday mode (on and off), Energy saving (on and off), Set temperature, fridge (1 to 8 °C), Fast cooling, fridge (on and off), Set temperature, freezer (-24 to -16 °C), Fast cooling, freezer (on and off).

**An idea:** Get a message when the machine is ready.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Sign in at developer.electrolux.one with the account of your Electrolux or AEG app.
2. Make an API key there.
3. Press *Generate token* and copy the **refresh token**. The hub renews it by itself after that.

## Compared with Home Assistant

Built on the brand's own open service, as Home Assistant's *Electrolux*. That one gets changes at once, can start programs and has robot vacuums with maps. Here the hub asks every two minutes. Ovens and hobs are only read, for safety.
