# IKEA DIRIGERA

**In Home Assistant:** [dirigera_platform](https://github.com/sanjoyg/dirigera_platform), from the community  
**Compared with:** the version of December 2026 (`3743cc6`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Power (W), Energy (kWh), Temperature (°C), Humidity (%), PM2.5 (µg/m³), VOC index, Open, Battery (%), Change the filter.

**You can change:** Light (on and off), Brightness (1 to 100 %), Colour temperature (2202 to 4000 K), On (on and off), Closed (0 to 100 %), Fan (Off, Low, Medium, High, Automatic).

**An idea:** Turn things on by time, price or another value.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Add the integration with the address of the hub. When the status asks for it, press the round button under the DIRIGERA hub once. The hub then gives a key, which is kept.

## Compared with Home Assistant

Home Assistant has no own integration for DIRIGERA; people use the community's *dirigera_platform*, HomeKit or Matter. This one asks the same local API as the community's. Colours, scenes and remote controls are left out. The older TRÅDFRI gateway speaks another protocol and is not covered.
