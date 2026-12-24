**In Home Assistant:** [Nuki Bridge](https://www.home-assistant.io/integrations/nuki/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Locks and alarms  
**Reached:** At home, read now and then

## Supported devices

Nuki smart locks and openers through a Nuki Bridge at home.

## Prerequisites

Needs a Nuki Bridge, or the bridge that is built in a smart lock and switched on for developers. In the Nuki app, open the bridge and switch on **HTTP API**; note the address, the port and the token. Unlocking and opening are not allowed until you switch them on in the settings of this integration. Think about who can reach the hub first.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Battery** (%)

**Binary sensors**

- **Door open**: on when open
- **Motor stuck**: on when something is wrong
- **Battery low**: on when it is low

**Switches**

- **Locked**
- **Ring to open**

**Buttons**

- **Unlock and open the door**
- **Open the door**

## Differences from Home Assistant

Locks and openers as in Home Assistant: state, door sensor, battery, locking, unlocking and opening. The bridge is asked every half minute; Home Assistant also gets told by the bridge at once. Ringing at the door as an event is left out. Newer locks can also be reached by MQTT.
