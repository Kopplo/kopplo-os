# Luxtronik (alpha innotec, Novelan)

**In Home Assistant:** [luxtronik](https://github.com/BenPru/luxtronik), from the community  
**Compared with:** version 2026.12.22 (`185cb9c`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Heating, Hot water status, Return (°C), Return, wanted (°C), Supply line (°C), Room (°C), Outdoor (°C), Heat source in (°C), Heat source out (°C), Hot water (°C), Hot water, wanted (°C), Fault number, Heat power (W), Power (W), Electricity in total (kWh), Electricity for hot water (kWh), Heat in total (kWh).

**You can change:** Heating is controlled by (The heat pump's own, Fixed temperature, Own with a shift), Heating, fixed return temperature (15 to 60 °C), Heating, shift (-5 to 5 K), Hot water is controlled by (The heat pump's own, Fixed temperature, Own with a shift), Hot water, fixed temperature (30 to 65 °C), Hot water, shift (-10 to 10 K).

**An idea:** Heat the water when electricity is cheapest, and lower the heating while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The controller needs software 3.90 or later. Turn on the smart home interface (Modbus TCP) in the heat pump's settings under *System setup*, and give it network.

## Compared with Home Assistant

Home Assistant's own integration and the community's *Luxtronik* read all parameters through another port that has no description from the maker. This one uses the maker's own smart home interface: fewer values, but made for control. To shift the heating after the price, choose *Own with a shift* and set the shift. Change settings with care: a heat pump answers slowly, and small steps are best.
