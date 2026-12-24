# SABnzbd

The download program SABnzbd: speed, what is left, state, free space, and pausing it.

**In Home Assistant:** [SABnzbd](https://www.home-assistant.io/integrations/sabnzbd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home and internet, read now and then

## Supported devices

The download program SABnzbd.

## Prerequisites

The key stands in SABnzbd under Config, General, Security.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **SABnzbd** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as http://192.168.1.50:8080**: With `http://` or `https://` in front, and the port if there is one.
- **API key**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Speed** (MB/s)
- **Left to fetch** (GB)
- **Size of the queue** (GB)
- **In the queue**
- **Free space** (GB)
- **Time left**

### Switches

- **Paused**

## Examples

Get a message when something is down.

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Most of what Home Assistant shows, and pausing. Totals for the day, week and month and a limit of speed are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **SABnzbd** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
