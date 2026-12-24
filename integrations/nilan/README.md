# Nilan

**In Home Assistant:** [nilan](https://github.com/veista/nilan), from the community  
**Compared with:** version 1.2.28 (`6cdbbfe`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Extract air (°C), Exhaust air (°C), Supply air (°C), Outdoor air (°C), Hot water, top (°C), Hot water, bottom (°C), Room (°C), Humidity (%), CO2 (ppm), Status, Supply fan, step, Extract fan, step, Days to a new filter (d), Heat recovery (%).

**You can change:** On (on and off), Mode (Heating, Cooling, Automatic), Fan step (0 to 4), Temperature (5 to 30 °C), Hot water, wanted (10 to 60 °C).

**An idea:** Air more when the humidity or the carbon dioxide rises, and less while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Newer units with CTS602 HMI 350T have a network socket and Modbus TCP. Older ones have RS485: connect it to an adapter for the network, speed 19200, even parity. The unit's bus number is 30 from the factory.

## Compared with Home Assistant

The community integration *Nilan* reads the same registers and changes what it shows after the model. The heat pump part (GEO and AIR) and the settings for air quality are left out.
