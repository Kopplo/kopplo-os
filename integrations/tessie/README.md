# Tesla through Tessie

**In Home Assistant:** [Tessie](https://www.home-assistant.io/integrations/tessie/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Awake, Battery (%), Range (km), Charging, Charging power (kW), Energy this time (kWh), Charging current (A), Voltage (V), Time until full (min), Temperature inside (°C), Temperature outside (°C), Driven in total (km), Locked, Sentry mode, Tyre, front left (bar), Tyre, front right (bar), Tyre, rear left (bar), Tyre, rear right (bar).

**You can change:** Charge (on and off), Charge to (50 to 100 %), Highest current (5 to 32 A), Climate (on and off).

**An idea:** Charge until the car has what it needs, at the cheapest time.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need a subscription at tessie.com with your car connected. Make an access token at dash.tessie.com under *Settings, API*. Reading does not wake the car.

## Compared with Home Assistant

Home Assistant's *Tessie* has about a hundred values and buttons more, such as seats, windows, boot, navigation and the Powerwall. Locking and unlocking the car is left out on purpose.
