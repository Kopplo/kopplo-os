# Home Assistant

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet

## What you get

**You can read:** Power (W), Temperature (°C), Door.

**You can change:** Pump (on and off), Wanted temperature (7 to 30 °C), House (Home, Away), Goal (0 to 10).

**An idea:** Turn things on by time, price or another value.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In Home Assistant, open your profile, *Security*, and make a *Long-lived access token*. Find the entity IDs under *Developer tools*, *States*, and type those you want, such as `sensor.outdoor_temperature, switch.pump`. At most 30.

## Compared with Home Assistant

For homes with both: the hub can use what only Home Assistant can reach, such as Zigbee devices or an integration that the hub lacks. The other way round, Home Assistant can read the hub through its API. It uses HTTP at home; with HTTPS on Home Assistant, use its address without it.
