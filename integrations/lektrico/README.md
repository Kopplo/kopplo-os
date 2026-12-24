# Lektri.co

**In Home Assistant:** [Lektrico Charging Station](https://www.home-assistant.io/integrations/lektrico/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Charging power (W), Energy this time (kWh), Energy in total (kWh), Temperature (°C), Current, phase 1 to 3 (A), Voltage, phase 1 to 3 (V).

**You can change:** Highest current (0 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The charger has to be on the home network and open for local control without a login, as it is from the factory.

## Compared with Home Assistant

Home Assistant's *Lektrico* integration uses the same interface and has the load balancer, the lamps and the number of phases as well. *Highest current*: 0 pauses the charging, 6 A is the lowest a car understands.
