# SwitchBot

**In Home Assistant:** [SwitchBot Cloud](https://www.home-assistant.io/integrations/switchbot_cloud/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Humidity (%), Battery (%), Open, Voltage (V), Power (W), Current (A), Stuck, Door open, State.

**You can change:** On (press), Off (press), Open (0 to 100 %), Stop (press), Locked (on and off), Brightness (1 to 100 %), Colour temperature (2700 to 6500 K), Start (press), Back to the dock (press).

**An idea:** Turn things on by time, price or another value.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need a SwitchBot hub, and **Cloud Services** switched on for each device. In the SwitchBot app: Profile, Preferences, About, tap the version ten times, then **Developer Options** gives the token and the secret. Unlocking is not allowed until you switch it on in the settings of this integration.

## Compared with Home Assistant

Most of what Home Assistant's SwitchBot Cloud does: sensors, plugs, relays, curtains, roller shades, locks, lamps, Bot, vacuums and on and off of taught remotes. Left out are the settings of humidifiers, air purifiers and fans beyond on and off, blinds that tilt, temperature of air conditioners by remote, and pictures. SwitchBot meters also work without the cloud through the Bluetooth integration.
