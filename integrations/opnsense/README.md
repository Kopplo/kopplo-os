# OPNsense

The router and firewall OPNsense: internet connections with loss and delay, load, memory, how long it has been on, and updates waiting.

**In Home Assistant:** [OPNsense](https://www.home-assistant.io/integrations/opnsense/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

The router and firewall OPNsense.

## Prerequisites

In OPNsense, open System, Access, Users. Make a user with the rights *System: Gateways*, *Lobby: Dashboard* and *System: Firmware*, and make an API key for that user.

The hub accepts the router's own certificate.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **OPNsense** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the router**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **API key**: Kept on the hub only, and never shown again.
- **API secret**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Loss** (%)
- **Delay** (ms)
- **On for**
- **Load**
- **Memory used** (%)
- **Version**

### Binary sensors

- **Online**: on while connected
- **Update waiting**: on when there is one

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something is down.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is down

- **When** *Online* has been off for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Connections, load, memory and updates. Rules, traffic for each network, clients, VPN and switching services on and off are left out: a hub at home should not be able to open the firewall.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *API key* and *API secret* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **OPNsense** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
