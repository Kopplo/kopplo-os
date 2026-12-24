# Nuki

**In Home Assistant:** [Nuki Bridge](https://www.home-assistant.io/integrations/nuki/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Door open, Motor stuck, Battery (%), Battery low.

**You can change:** Locked (on and off), Unlock and open the door (press), Ring to open (on and off), Open the door (press).

**An idea:** Lower the heating and turn off the lights when the house is locked.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Needs a Nuki Bridge, or the bridge that is built in a smart lock and switched on for developers. In the Nuki app, open the bridge and switch on **HTTP API**; note the address, the port and the token. Unlocking and opening are not allowed until you switch them on in the settings of this integration. Think about who can reach the hub first.

## Compared with Home Assistant

Locks and openers as in Home Assistant: state, door sensor, battery, locking, unlocking and opening. The bridge is asked every half minute; Home Assistant also gets told by the bridge at once. Ringing at the door as an event is left out. Newer locks can also be reached by MQTT.
