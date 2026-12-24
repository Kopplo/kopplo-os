# NETIO

NETIO power sockets and PDUs with a network connection: each output on or off, with power, current and energy.

**In Home Assistant:** [Netio](https://www.home-assistant.io/integrations/netio/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

NETIO power sockets and PDUs with a network connection.

## Prerequisites

On the page of the NETIO, open **M2M API Protocols, JSON API**: switch it on, allow reading and writing, and choose a user name and password. Works with NETIO 4, PowerCable, PowerPDU, PowerBOX and others with JSON API.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **NETIO** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the NETIO**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name for JSON API**: The one you sign in with. Can be left empty.
- **Password for JSON API**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Voltage** (V)
- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Current** (A)

### Switches

- **On**

### Buttons

- **Off and on again**

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Outputs with on and off, as in Home Assistant, and also power, current, energy, and off and on again. Home Assistant uses NETIO's older push connection.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **NETIO** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
