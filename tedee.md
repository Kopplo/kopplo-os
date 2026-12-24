**In Home Assistant:** [Tedee](https://www.home-assistant.io/integrations/tedee/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Locks and alarms  
**Reached:** At home, read now and then

## Supported devices

tedee smart locks through a tedee bridge at home.

## Prerequisites

Needs a tedee bridge. In the tedee app, open the bridge, Settings, **Local API**: switch it on, choose the token that is sent encrypted, and copy the token here. Unlocking and opening are not allowed until you switch them on in the settings of this integration.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Battery** (%)

**Binary sensors**

- **In contact**: on while connected
- **Charging**: on while it charges
- **Door open**: on when open

**Switches**

- **Locked**

**Buttons**

- **Unlock and open the door**

## Differences from Home Assistant

The same as in Home Assistant: state, door sensor, battery, locking, unlocking, and pulling the latch. The bridge is asked every 20 seconds; Home Assistant also gets told by the bridge at once.
