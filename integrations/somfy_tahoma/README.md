# Somfy TaHoma

**In Home Assistant:** [Overkiz](https://www.home-assistant.io/integrations/overkiz/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery (%), Closed, Temperature (°C), Open.

**You can change:** Open (0 to 100 %), Close (press), Stop (press), Favourite position (press), Tilt (0 to 100 %), On (on and off), Brightness (0 to 100 %).

**An idea:** Turn things on by time, price or another value.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Works with TaHoma, TaHoma switch and Connexoon. In the TaHoma app, open the menu of the box, tap the version number seven times to switch on **Developer mode**, and then make a token under Developer mode. Copy it here. Opening garage doors, gates and locks is not allowed until you switch it on in the settings of this integration.

## Compared with Home Assistant

The same local connection as Home Assistant's Overkiz integration, for the common devices. Left out are the cloud with Atlantic Cozytouch, Hitachi and others, alarms, heating by Somfy, and devices with the older radio RTS that do not tell where they are: for those only the buttons work, and only if the box reports a state.
