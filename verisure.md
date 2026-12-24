**In Home Assistant:** [Verisure](https://www.home-assistant.io/integrations/verisure/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Locks and alarms  
**Reached:** Internet, read now and then

## Prerequisites

1. Make a user of its own for the hub in *My Pages*, with only the rights it needs, so that you can take it away again.
2. Verisure may send a code to the phone of that user. The hub then says so: write the code in **Code from Verisure** on its card. It is remembered, so this is needed once.
3. To switch the alarm or a lock, write that user's code in the settings. Switching off and unlocking must be allowed there too.

Verisure has no official way in for others, and it can stop working without notice. The hub is no replacement for the alarm.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Changed by**
- **Temperature** (°C)

**Binary sensors**

- **Connected**: on while connected
- **Back door**: on when open

**Switches**

- **Front door locked**
- **Lamp**

**Selects**

- **Alarm**: Off, Home, Away, Changing

## Differences from Home Assistant

The alarm, doors, locks, plugs, climate and connection. Cameras and pictures, automatic locking and the lock's volume are left out.
