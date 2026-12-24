# SunSpec

**In Home Assistant:** [ha-sunspec](https://github.com/CJNE/ha-sunspec), from the community  
**Tried on a real device:** not yet

## Before you start

1. Switch on Modbus TCP in the inverter: on SolarEdge in SetApp, on Fronius on its web page with the type *SunSpec*, on SMA in its settings.
2. The unit number is often 1, on SMA 126. A Fronius meter is often 200 or 240.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *SunSpec* reads the same standard. The hub finds out by itself which parts the device has: inverter, strings, meters and battery. Reading only.
