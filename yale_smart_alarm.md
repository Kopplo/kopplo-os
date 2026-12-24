**In Home Assistant:** [Yale Smart Living](https://www.home-assistant.io/integrations/yale_smart_alarm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Locks and alarms  
**Reached:** Internet, read now and then

## Prerequisites

Use the login of the app Yale Home or Yale Smart Living, for an alarm with the hub that this app shows. Switching off the alarm and unlocking must be allowed in the settings, and unlocking needs a code that works on the lock.

The hub is no replacement for the alarm.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Smoke alarm** (°C)

**Binary sensors**

- **Device1 open**: on when open
- **Device4**: on when open
- **Device4: low battery**: on when it is low
- **Device5**: on when open
- **Device5: low battery**: on when it is low
- **Device7 open**: on when open
- **Device8 open**: on when open
- **Device9 open**: on when open
- **Power cut**: on when something is wrong
- **Low battery**: on when it is low
- **Tampering**: on when somebody has opened it
- **Radio disturbed**: on when something is wrong

**Switches**

- **Device1 locked**
- **Device2 locked**
- **Device3 locked**
- **Device7 locked**
- **Device8 locked**
- **Device9 locked**

**Selects**

- **Alarm**: Off, Home, Away

## Differences from Home Assistant

The alarm, doors, locks, temperatures and faults. The panic button, automatic locking and the lock's volume are left out.
