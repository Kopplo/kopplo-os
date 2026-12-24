# Zendure SolarFlow

**In Home Assistant:** [zendure-ha](https://github.com/zendure/zendure-ha), from the community  
**Compared with:** version 1.0.0 (`0b7b848`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Battery (%), Power to the house (W), Power from the grid to the battery (W), Solar power, input 1 to 2 (W), Status, Power from the battery (W).

**You can change:** Mode (Charge from the grid, Give to the house), Highest power to the house (0 to 2400 W), Highest power from the grid (0 to 2400 W), Charge to (70 to 100 %), Keep at least (0 to 50 %).

**An idea:** Charge the battery in the cheap hours and use it in the expensive ones.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The local interface is off in newer firmware until you add a HEMS in the Zendure app and leave it again. The older Hub 1200, Hub 2000 and Ace speak MQTT instead.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Zendure* uses the same interface and Zendure's cloud. The device remembers every limit in its memory, so do not change them every few seconds.
