# AhoyDTU

**In Home Assistant:** [ahoy](https://github.com/lumapu/ahoy), from the community  
**Compared with:** the version of December 2026 (`43a9d45`)  
**Tried on a real device:** not yet

## What you get

**You can read:** In contact, Power (W), Energy today (kWh), Energy in total (kWh), Voltage (V), Current (A), Frequency (Hz), Temperature (°C), Power from the panels (W), East, power (W), East, energy today (kWh), East, voltage (V), West, power (W), West, energy today (kWh), West, voltage (V).

**You can change:** Give at most (2 to 100 %), On (on and off).

**An idea:** Charge the battery in the cheap hours and use it in the expensive ones.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The AhoyDTU must be on the home network. If its page has a password for settings, write it here to be able to change things.

## Compared with Home Assistant

AhoyDTU can also send its values over MQTT, which Home Assistant finds by itself; here it is asked directly. A limit is forgotten when the inverter has been dark, so that it never stays low by mistake. For the similar *OpenDTU* there is a package of its own.
