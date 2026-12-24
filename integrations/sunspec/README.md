# SunSpec

**In Home Assistant:** [ha-sunspec](https://github.com/CJNE/ha-sunspec), from the community  
**Compared with:** version 0.2.1 (`17dfe2a`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Power (W), Energy (kWh), Current (A), Voltage L1 (V), Voltage L2 (V), Voltage L3 (V), Frequency (Hz), Solar power (W), Solar voltage (V), Temperature (°C), State, String 1 to 2 (W), Battery (%), Battery state, Meter power (W), Meter power L1 (W), Meter power L2 (W), Meter power L3 (W), Exported (kWh), Imported (kWh).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Switch on Modbus TCP in the inverter: on SolarEdge in SetApp, on Fronius on its web page with the type *SunSpec*, on SMA in its settings.
2. The unit number is often 1, on SMA 126. A Fronius meter is often 200 or 240.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *SunSpec* reads the same standard. The hub finds out by itself which parts the device has: inverter, strings, meters and battery. Reading only.
