# Verisure

The alarm, doors, windows, locks, smart plugs and climate detectors of Verisure.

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

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Verisure** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **E-mail**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Code for the alarm and locks, needed for control**: Kept on the hub only, and never shown again. Can be left empty.
- **Let the hub switch off the alarm**
- **Let the hub unlock doors**: Off from the start: then the hub can lock but never unlock.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 120 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Changed by**
- **Temperature** (°C)

### Binary sensors

- **Connected**: on while connected
- **Back door**: on when open

### Switches

- **Front door locked**
- **Lamp**

### Selects

- **Alarm**: Off, Home, Away, Changing

## Examples

Lower the heating and turn off the lights when the house is locked.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Back door* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### All off when you leave

- **When** *Front door locked* shows that the home is locked
- **Then** turn off the lights and lower the heating

## Data updates

The hub asks the service for new values every 120 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The alarm, doors, locks, plugs, climate and connection. Cameras and pictures, automatic locking and the lock's volume are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Verisure** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
