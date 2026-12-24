# Tesla through Teslemetry

**In Home Assistant:** [Teslemetry](https://www.home-assistant.io/integrations/teslemetry/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery (%), Range (km), Charging, Charging power (kW), Energy this time (kWh), Charging current (A), Voltage (V), Time until full (min), Temperature inside (°C), Temperature outside (°C), Driven in total (km), Locked, Sentry mode, Tyre, front left (bar), Tyre, front right (bar), Tyre, rear left (bar), Tyre, rear right (bar).

**You can change:** Charge (on and off), Charge to (50 to 100 %), Highest current (5 to 16 A), Climate (on and off).

**An idea:** Charge until the car has what it needs, at the cheapest time.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need an account at teslemetry.com with your car connected, and an access token from its console. Every question costs a little there; every two minutes is a good balance. A sleeping car is not woken.

## Compared with Home Assistant

Home Assistant's *Teslemetry* gets the values streamed at once, and has many more, also for Powerwall and Tesla's wall connector. Locking and unlocking is left out on purpose. Tesla's own service, *Tesla Fleet*, needs a public address of your own and is not made.
