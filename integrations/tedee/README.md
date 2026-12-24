# tedee

**In Home Assistant:** [Tedee](https://www.home-assistant.io/integrations/tedee/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** In contact, State, Battery (%), Charging, Door open.

**You can change:** Locked (on and off), Unlock and open the door (press).

**An idea:** Lower the heating and turn off the lights when the house is locked.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Needs a tedee bridge. In the tedee app, open the bridge, Settings, **Local API**: switch it on, choose the token that is sent encrypted, and copy the token here. Unlocking and opening are not allowed until you switch them on in the settings of this integration.

## Compared with Home Assistant

The same as in Home Assistant: state, door sensor, battery, locking, unlocking, and pulling the latch. The bridge is asked every 20 seconds; Home Assistant also gets told by the bridge at once.
