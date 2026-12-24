# Synology NAS

Synology DiskStation: processor, memory, network, volumes and the temperature of the disks.

**In Home Assistant:** [Synology DSM](https://www.home-assistant.io/integrations/synology_dsm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Synology DiskStation.

## Prerequisites

Make a user of its own for the hub on the NAS, in the group *administrators* (Synology shows these numbers to administrators only), without two-step login and without access to folders. With *https* on, the hub accepts the NAS's own certificate.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Synology NAS** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the NAS**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `5000` from the start.
- **Use https (usually port 5001)**: Off from the start.
- **User name**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Processor** (%)
- **Memory used** (%)
- **Received** (kB/s)
- **Sent** (kB/s)
- **Volume 1, used** (%)
- **Volume 1, free** (TB)
- **Drive 1, temperature** (°C)

### Binary sensors

- **Volume 1, all is well**
- **Drive 1, all is well**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something is down.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Too warm

- **When** *Drive 1, temperature* is above 70 °C for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Synology DSM* can also show cameras and photos, restart and shut down the NAS, tell about updates and take backups. Here is only what warns you: load, space and disks.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Synology NAS** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
