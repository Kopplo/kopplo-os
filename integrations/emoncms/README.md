# Emoncms (OpenEnergyMonitor)

The feeds of your own Emoncms server, such as an emonPi: power, energy, temperature and all else it collects.

**In Home Assistant:** [Emoncms](https://www.home-assistant.io/integrations/emoncms/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

The feeds of your own Emoncms server, such as an emonPi.

## Prerequisites

In Emoncms: *My account*, copy the API key for reading only.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Emoncms (OpenEnergyMonitor)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of Emoncms, with its folder, such as 192.168.1.5/emoncms**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read API key**: Kept on the hub only, and never shown again.
- **Only these feeds (numbers, with commas between)**: Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Emonpi, use** (W)
- **Emonpi, use_kwh** (kWh)

This integration only reads. Nothing can be changed with it.

## Examples

Follow the use day by day in the history.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Notice what uses much

- **When** *Emonpi, use* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as Home Assistant's *Emoncms*. A server on the internet, such as emoncms.org, is not reached yet.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Read API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Emoncms (OpenEnergyMonitor)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
