# Indevolt

**In Home Assistant:** [Indevolt](https://www.home-assistant.io/integrations/indevolt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery (%), State, Battery power, plus is discharging (W), Solar power (W), Solar energy today (kWh), Solar energy in total (kWh), Power taken from the socket (W), Power given to the home (W), Meter, plus is buying (W), Size of the battery (kWh), Charged today (kWh), Discharged today (kWh), Charged in total (kWh), Discharged in total (kWh), Voltage (V).

**You can change:** Works by (Use your own power, By its schedule, Steered by the hub), The battery shall (Rest, Charge, Discharge), With the power (50 to 2400 W), Charge to (10 to 100 %), Lowest charge (0 to 100 %), Highest output (0 to 10800 W), May charge from the grid (on and off).

**An idea:** Charge the battery in the cheap hours and use it in the expensive ones.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In Indevolt's app: open the battery, *Settings, API*, and switch on the local API. Give the battery a fixed address in the router.

To charge or discharge at will, choose **Steered by the hub** first. To go back, choose **Use your own power**.

## Compared with Home Assistant

The same local service and orders as Home Assistant's *Indevolt*. That one also shows each battery pack.
