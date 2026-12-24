# Solarman

Solarman meters and plugs with open data: the smart plug SP-2W-EU, the P1 reader P1-2W and the clamp meter.

**In Home Assistant:** [Solarman](https://www.home-assistant.io/integrations/solarman/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

Solarman meters and plugs with open data.

## Prerequisites

Switch on *Open data* for the device in the Solarman app, under its local settings.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Solarman** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the device**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Voltage** (V)
- **Current** (A)
- **Used in total** (kWh). It counts up, for the use of a day or a month.
- **Sent back in total** (kWh). It counts up, for the use of a day or a month.

### Switches

- **On**

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Look after the main fuse

- **When** *Current* is above 16 A for 30 seconds
- **Then** lower the car charger or turn off the water heater
- **Afterwards** turn it on again when there is room

### Notice what uses much

- **When** *Power* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values and the switch of the plug.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Solarman** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
