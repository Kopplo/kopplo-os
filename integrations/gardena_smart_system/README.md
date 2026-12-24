# Gardena smart system

Gardena smart system: watering computers and controls, smart pump, power plugs, soil sensors and Sileno mowers.

**In Home Assistant:** [hass-gardena-smart-system](https://github.com/py-smart-gardena/hass-gardena-smart-system), from the community  
**Compared with:** version 3.4.0 (`1708d6b`)  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at developer.husqvarnagroup.cloud with the same account as in the app.
2. Press *Create application*, write any name, and `http://localhost` as redirect address.
3. Under *Connect new API*, connect *Authentication API* and *GARDENA smart system API*.
4. Copy the *Application key* and the *Application secret*.

Gardena allows about 3,000 questions a month, so the hub asks every 15 minutes, and right after something is changed here.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Gardena smart system** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Application key**
- **Application secret**: Kept on the hub only, and never shown again.
- **Water for (minutes) when a valve is turned on**: From 1 to 240, 10 from the start.
- **Read every (seconds)**: How often the values are read. From 600 to 3600, 900 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Signal** (%)
- **Drip, what it does**
- **Soil moisture** (%)
- **Soil temperature** (°C)
- **What it does**
- **Hours in total** (h)
- **Last fault**

### Binary sensors

- **In contact**: on while connected

### Switches

- **Drip**
- **On**

### Buttons

- **Follow the schedule**
- **Mow for three hours**
- **Park until the next time**
- **Park until told otherwise**

## Examples

Leave out the watering when rain is on its way, or send the mower home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### No watering in the rain

- **When** the rain expected today is more than 5 mm
- **Then** turn off *Drip*

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 900 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration is told of changes at once, over a lasting connection; here they come every 15 minutes. Home Assistant's own *Gardena Bluetooth* is for other devices, the ones with Bluetooth. The first garden of the account is used.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Application secret* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Gardena smart system** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
