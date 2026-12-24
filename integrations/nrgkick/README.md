# NRGkick

**In Home Assistant:** [NRGkick](https://www.home-assistant.io/integrations/nrgkick/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Power (W), Energy this time (kWh), Energy in total (kWh), Current (A), Current L1 (A), Current L2 (A), Current L3 (A), Voltage L1 (V), Voltage L2 (V), Voltage L3 (V), Temperature of the box (°C).

**You can change:** Charge with at most (6 to 32 A), Charge (on and off), Stop after, 0 is never (0 to 100 kWh), Phases (1, 2, 3).

**An idea:** Let an automation start charging when electricity is cheap, or when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In the NRGkick app: *Extended, Local API*, switch on JSON, and the login if you want one. Give it a fixed address in the router.

## Compared with Home Assistant

The same service and controls as Home Assistant's *NRGkick*, which has more values such as the mobile network and each connector's temperature.
