# Huum

Huum saunas: temperature, wanted temperature, door, lamp and heating.

**In Home Assistant:** [Huum](https://www.home-assistant.io/integrations/huum/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** Internet, read now and then

## Prerequisites

Use the same login as in the Huum app. Starting must be allowed in the settings here, and the sauna is never started while the door is open. **Look inside the sauna before it is started.** In many countries a sauna may only be started from afar with a door guard.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Huum** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **E-mail**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.
- **Temperature at the start (°C)**: From 40 to 110, 80 from the start.
- **Allow the hub to start the sauna**: Off from the start: then the hub can turn it off but never on.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Temperature** (°C)

### Binary sensors

- **Door**: on when open

### Switches

- **Heating**
- **Lamp**

### Numbers

- **Wanted temperature**: 40 to 110 °C

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Door* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Light at dusk

- **When** the sun sets
- **Then** turn on *Lamp*
- **Afterwards** turn it off at 23:00

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Temperature, door, lamp and heating as there. Setting the humidity of the steamer is left out. There, starting needs no permission.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Huum** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
