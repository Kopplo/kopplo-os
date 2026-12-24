# qBittorrent

The download program qBittorrent: speed down and up, how many are active, free space and slow mode.

**In Home Assistant:** [qBittorrent](https://www.home-assistant.io/integrations/qbittorrent/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home and internet, read now and then

## Supported devices

The download program qBittorrent.

## Prerequisites

Switch on the web page of qBittorrent in its settings, with a user name and a password.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **qBittorrent** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as http://192.168.1.50:8080**: With `http://` or `https://` in front, and the port if there is one.
- **User name**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Speed down** (MB/s)
- **Speed up** (MB/s)
- **Fetched in all** (GB)
- **Sent in all** (GB)
- **Free space** (GB)
- **Connection**
- **All**
- **Active**
- **Finished**

### Switches

- **Slow mode**

## Examples

Get a message when something is down.

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Speeds, totals, counts, free space and slow mode, as in Home Assistant. Limits of speed and the lists are left out. With very many downloads the answer becomes too large for the hub.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **qBittorrent** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
