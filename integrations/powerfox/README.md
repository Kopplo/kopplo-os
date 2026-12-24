# Powerfox (poweropti)

Powerfox readers on the electricity meter through Powerfox' service: power now, energy bought and sold. Heat and water meters as well.

**In Home Assistant:** [Powerfox Cloud](https://www.home-assistant.io/integrations/powerfox/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** Internet, read now and then

## Prerequisites

The e-mail and password of the Powerfox app.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Powerfox (poweropti)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **E-mail**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power, plus is buying** (W)
- **Energy from the grid** (kWh)
- **Energy, high tariff** (kWh)
- **Energy, low tariff** (kWh)
- **Energy to the grid** (kWh)

### Binary sensors

- **In contact**: on while connected

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Notice what uses much

- **When** *Power, plus is buying* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as Home Assistant's *Powerfox*. A reader with the local interface switched on is better read directly: *Powerfox at home*.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Powerfox (poweropti)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
