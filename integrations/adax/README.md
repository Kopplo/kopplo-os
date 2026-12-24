# Adax

Adax radiators through the Adax cloud: temperature, set temperature, heating on or off and energy for each room.

**In Home Assistant:** [Adax](https://www.home-assistant.io/integrations/adax/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

In the Adax Wi-Fi app, choose Account, then **Remote user client API** and **Add credential**. The app shows a password once: copy it here. The account ID stands on the same account page. Adax takes at most one question every half minute, so a change is seen after about 30 seconds.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Adax** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Account ID**: The one you sign in with.
- **Password for the interface**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Energy** (kWh). It counts up, for the use of a day or a month.

### Switches

- **Heating**

### Numbers

- **Set temperature**: 5 to 35 °C

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Set temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as Home Assistant's connection through the cloud: rooms with temperature, set temperature, heating on or off, and energy. Home Assistant can also reach some heaters at home, after a pairing over Bluetooth; that is left out here.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password for the interface* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Adax** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
