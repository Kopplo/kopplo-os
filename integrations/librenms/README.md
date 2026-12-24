# LibreNMS

LibreNMS, which watches network equipment: whether each device is up, how long it has run, and how many are down.

**In Home Assistant:** [LibreNMS](https://www.home-assistant.io/integrations/librenms/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home and internet, read now and then

## Supported devices

LibreNMS, which watches network equipment.

## Prerequisites

Make a key in LibreNMS under the gear, API, API Settings.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **LibreNMS** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as http://192.168.1.50**: With `http://` or `https://` in front, and the port if there is one.
- **API key**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 120 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Running for** (d)
- **Answers in** (ms)
- **Devices down**
- **Devices**

### Binary sensors

- **Up**: on while connected

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something is down.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is down

- **When** *Up* has been off for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 120 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Whether devices answer, how long they have run and how fast. More values for each device are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **LibreNMS** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
