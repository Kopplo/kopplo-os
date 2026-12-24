# Enphase Envoy

**In Home Assistant:** [Enphase Envoy](https://www.home-assistant.io/integrations/enphase_envoy/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Solar energy in total (kWh), Solar energy today (kWh), Power to the house (W), Energy used (kWh), Energy used today (kWh), Power from the grid (W), Mains voltage (V), Battery (%), Energy in the battery (kWh), Reserve (%).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

For gateways with firmware 7 or later. You need the account of the owner. The serial number is on the gateway and in the app. The gateway shows a certificate that it made itself; the hub accepts that only on the home network.

## Compared with Home Assistant

Home Assistant's *Enphase Envoy* integration does the same, also with the cloud only for the token, and has each inverter and the settings of the battery as well.
