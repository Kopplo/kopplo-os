# AdGuard Home

AdGuard Home: DNS questions, how many were blocked, and protection, filtering and safe browsing on or off.

**In Home Assistant:** [AdGuard Home](https://www.home-assistant.io/integrations/adguard/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

AdGuard Home.

## Prerequisites

Write the address with its port, such as `192.168.1.5:3000` or `192.168.1.5:80`. The user name and password are those of AdGuard Home's own page.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **AdGuard Home** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of AdGuard Home**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name**: The one you sign in with. Can be left empty.
- **Password**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **DNS questions**
- **Blocked**
- **Blocked by parental control**
- **Blocked as harmful**
- **Safe searches**
- **Average time for an answer** (ms)
- **Share blocked** (%)

### Binary sensors

- **Running**: on while it runs

### Switches

- **Protection**
- **Safe browsing**
- **Parental control**
- **Filtering**
- **Log of questions**

## Examples

Get a message when something is down.

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same numbers and switches as Home Assistant's *AdGuard Home*. Its actions for adding and refreshing filter lists, and the number of rules, are left out: do that on AdGuard Home's page.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **AdGuard Home** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
