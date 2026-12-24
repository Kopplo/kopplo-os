# Tesla Powerwall

**In Home Assistant:** [Tesla Powerwall](https://www.home-assistant.io/integrations/powerwall/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery power, plus is discharging (W), Power used at home (W), Solar power (W), Grid, plus is buying (W), Charged in total (kWh), Discharged in total (kWh), Energy from the grid (kWh), Energy to the grid (kWh), Solar energy in total (kWh), Energy used at home (kWh), Battery (%), The grid is there.

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The password is the last five characters of the one on the gateway's label, or the one you chose. Give the gateway a fixed address in the router. A Powerwall 3 answers only when the hub is on the gateway's own network.

## Compared with Home Assistant

The same local values as Home Assistant's *Tesla Powerwall*. Going off the grid by a switch is left out on purpose. Settings such as the reserve are changed in Tesla's app.
