# UPS with NUT

**In Home Assistant:** [Network UPS Tools (NUT)](https://www.home-assistant.io/integrations/nut/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery (%), Time left (min), Voltage in (V), Load (%), Status, Mains power.

It only reads; nothing can be changed.

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

On a Synology: *Control Panel, Hardware & Power, UPS*, turn on the network UPS server and allow the hub's address. On your own server `upsd` has to listen on the network (`LISTEN 0.0.0.0 3493`). User name and password can usually be left empty for reading.

## Compared with Home Assistant

Home Assistant's *Network UPS Tools* shows about 90 values and can send commands such as a test of the battery or turning off the outlets; those are left out on purpose.
