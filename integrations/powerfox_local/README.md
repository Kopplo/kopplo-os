# Powerfox at home (poweropti)

A Powerfox reader on the electricity meter, read directly on the home network: power now, energy bought and sold.

**In Home Assistant:** [Powerfox Local](https://www.home-assistant.io/integrations/powerfox_local/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

A Powerfox reader on the electricity meter, read directly on the home network.

## Prerequisites

In the Powerfox app, switch on the local interface of the poweropti and copy the API key.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Powerfox at home (poweropti)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the poweropti**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **API key**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 10 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power from the grid** (W)
- **Energy from the grid** (kWh)
- **Energy, high tariff** (kWh)
- **Energy, low tariff** (kWh)
- **Energy to the grid** (kWh)

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Notice what uses much

- **When** *Power from the grid* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 10 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as Home Assistant's *Powerfox Local*.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Powerfox at home (poweropti)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
