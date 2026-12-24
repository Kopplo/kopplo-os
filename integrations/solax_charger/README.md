# SolaX charger

**In Home Assistant:** [homeassistant-solax-modbus](https://github.com/wills106/homeassistant-solax-modbus), from the community  
**Compared with:** version 2026.12.01 (`b561cd2`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Voltage, phase 1 to 3 (V), Current, phase 1 to 3 (A), Charging power (W), Energy in total (kWh), Status.

**You can change:** Mode (Stop, Fast, Eco, Green), Charging current (6 to 32 A).

**An idea:** Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The charger has RS485: connect it to an adapter for the network; speed 9600. Its number is usually 70.

## Compared with Home Assistant

Home Assistant's *SolaX Power* integration does not include the charger; the community integration *SolaX Modbus* reads the same registers.
