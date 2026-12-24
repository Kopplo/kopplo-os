**In Home Assistant:** [ha-sunspec](https://github.com/CJNE/ha-sunspec), from the community  
**Compared with:** version 0.2.1 (`17dfe2a`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Inverters, meters and batteries that follow the SunSpec standard, which many makes do.

## Prerequisites

1. Switch on Modbus TCP in the inverter: on SolarEdge in SetApp, on Fronius on its web page with the type *SunSpec*, on SMA in its settings.
2. The unit number is often 1, on SMA 126. A Fronius meter is often 200 or 240.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Current** (A)
- **Voltage L1** (V)
- **Voltage L2** (V)
- **Voltage L3** (V)
- **Frequency** (Hz)
- **Solar power** (W)
- **Solar voltage** (V)
- **Temperature** (°C)
- **State**
- **String 1 to 2** (W)
- **Battery** (%)
- **Battery state**
- **Meter power** (W)
- **Meter power L1** (W)
- **Meter power L2** (W)
- **Meter power L3** (W)
- **Exported** (kWh)
- **Imported** (kWh)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *SunSpec* reads the same standard. The hub finds out by itself which parts the device has: inverter, strings, meters and battery. Reading only.
