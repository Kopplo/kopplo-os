# Tibber Homevolt

**In Home Assistant:** [Homevolt](https://www.home-assistant.io/integrations/homevolt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery (%), Battery power, plus is discharging (W), State, Temperature (°C), Frequency (Hz), Can charge with (W), Can discharge with (W), Energy left in it (kWh), Error, Solar power (W), Solar energy in total (kWh), Grid, plus is buying (W), Energy from the grid (kWh), Energy to the grid (kWh).

**You can change:** Local control (on and off), The battery shall (Rest, Charge, Discharge, Charge from the sun), With the power (200 to 12000 W).

**An idea:** Charge the battery in the cheap hours and use it in the expensive ones.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Find the battery's address in your router. If it asks for a password, it is the one you chose for its own page.

Tibber normally steers the battery. Only when **Local control** is on does it listen to the hub, and then Tibber's plan and grid services stop until you turn it off again. Reading works all the time.

## Compared with Home Assistant

Home Assistant's *Homevolt* reads the same values. The orders are those of *homevolt-local* from the community, in a simpler form: one order at a time instead of a schedule.
