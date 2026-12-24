# UPS with NUT

Uninterruptible power supplies through a NUT server (Network UPS Tools), also in Synology and QNAP: status, battery, load and time left.

**In Home Assistant:** [Network UPS Tools (NUT)](https://www.home-assistant.io/integrations/nut/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Uninterruptible power supplies through a NUT server (Network UPS Tools), also in Synology and QNAP.

## Prerequisites

On a Synology: *Control Panel, Hardware & Power, UPS*, turn on the network UPS server and allow the hub's address. On your own server `upsd` has to listen on the network (`LISTEN 0.0.0.0 3493`). User name and password can usually be left empty for reading.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **UPS with NUT** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the NUT server**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `3493` from the start.
- **User name**: The one you sign in with. Can be left empty.
- **Password**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Time left** (min)
- **Voltage in** (V)
- **Load** (%)
- **Status**

### Binary sensors

- **Mains power**: on when there is power

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something is down.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Network UPS Tools* shows about 90 values and can send commands such as a test of the battery or turning off the outlets; those are left out on purpose.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **UPS with NUT** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
