# Luxtronik (alpha innotec, Novelan)

**In Home Assistant:** [luxtronik](https://github.com/BenPru/luxtronik), from the community  
**Tried on a real device:** not yet

## Before you start

The controller needs software 3.90 or later. Turn on the smart home interface (Modbus TCP) in the heat pump's settings under *System setup*, and give it network.

## Compared with Home Assistant

Home Assistant's own integration and the community's *Luxtronik* read all parameters through another port that has no description from the maker. This one uses the maker's own smart home interface: fewer values, but made for control. To shift the heating after the price, choose *Own with a shift* and set the shift. Change settings with care: a heat pump answers slowly, and small steps are best.
