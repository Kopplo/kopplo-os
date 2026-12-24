# SMLIGHT SLZB

SMLIGHT SLZB Zigbee adapters: temperatures, memory, how long the socket has been open, lamps, night mode and restarts.

**In Home Assistant:** [SMLIGHT SLZB](https://www.home-assistant.io/integrations/smlight/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

SMLIGHT SLZB Zigbee adapters.

## Prerequisites

Switch off "Disable web server when socket is connected" in the adapter, or it cannot be read while it is in use.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **SMLIGHT SLZB** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the adapter**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name, if one is set**: The one you sign in with. Can be left empty.
- **Password, if one is set**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Temperature of the Zigbee chip** (°C)
- **Temperature of the second chip** (°C)
- **Memory used** (kB)
- **Storage used** (kB)
- **Running for** (h)
- **Connected to the program for** (h)

### Binary sensors

- **Cable**: on while connected
- **Wi-Fi**: on while connected
- **VPN**: on while connected
- **Used by a program**: on while connected

### Buttons

- **Restart**
- **Restart the Zigbee chip**

## Examples

Get a message when something is down.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is down

- **When** *Cable* has been off for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Too warm

- **When** *Temperature* is above 70 °C for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Temperatures, memory, connections and restarts. Updates and the lamps are left out. The Zigbee devices themselves come in with Zigbee2MQTT and the integration *MQTT*.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **SMLIGHT SLZB** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
