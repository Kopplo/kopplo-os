# MikroTik

MikroTik routers with RouterOS 7: load, uptime, temperature, traffic of each port and who is connected by Wi-Fi.

**In Home Assistant:** [MikroTik](https://www.home-assistant.io/integrations/mikrotik/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

MikroTik routers with RouterOS 7.

## Prerequisites

RouterOS 7.1 or later, with *IP, Services, www* (or *www-ssl*) on. Make a user in a group that may only *read* and *rest-api*.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **MikroTik** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the router**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Use https**: Off from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Processor** (%)
- **Memory used** (%)
- **Running for** (d)
- **Cpu temperature** (°C)
- **Ether1, in** (Mbit/s)
- **Ether1, out** (Mbit/s)

### Binary sensors

- **Ether1**: on while connected

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something is down.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is down

- **When** *Ether1* has been off for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Too warm

- **When** *Cpu temperature* is above 70 °C for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Mikrotik* is about something else: which phones are at home. This one shows the router itself. Knowing who is at home is not made yet.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **MikroTik** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
