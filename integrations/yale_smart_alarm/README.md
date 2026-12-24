# Yale Smart Living

Yale's smart alarm: the alarm, doors and windows, locks, temperatures, and faults such as a power cut.

**In Home Assistant:** [Yale Smart Living](https://www.home-assistant.io/integrations/yale_smart_alarm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Locks and alarms  
**Reached:** Internet, read now and then

## Prerequisites

Use the login of the app Yale Home or Yale Smart Living, for an alarm with the hub that this app shows. Switching off the alarm and unlocking must be allowed in the settings, and unlocking needs a code that works on the lock.

The hub is no replacement for the alarm.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Yale Smart Living** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **E-mail**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Area of the alarm**: From 1 to 8, 1 from the start.
- **Code for the locks, needed to unlock**: Kept on the hub only, and never shown again. Can be left empty.
- **Let the hub switch off the alarm**
- **Let the hub unlock doors**: Off from the start: then the hub can lock but never unlock.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Smoke alarm** (°C)

### Binary sensors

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

### Switches

- **Device1 locked**
- **Device2 locked**
- **Device3 locked**
- **Device7 locked**
- **Device8 locked**
- **Device9 locked**

### Selects

- **Alarm**: Off, Home, Away

## Examples

Lower the heating and turn off the lights when the house is locked.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Device1 open* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### All off when you leave

- **When** *Device1 locked* shows that the home is locked
- **Then** turn off the lights and lower the heating

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The alarm, doors, locks, temperatures and faults. The panic button, automatic locking and the lock's volume are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Yale Smart Living** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
