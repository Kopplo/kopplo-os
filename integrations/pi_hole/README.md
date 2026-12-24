# Pi-hole

Pi-hole version 6 or later: DNS questions, how many were blocked, clients, and blocking on or off.

**In Home Assistant:** [Pi-hole](https://www.home-assistant.io/integrations/pi_hole/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Pi-hole version 6 or later.

## Prerequisites

Pi-hole has to be version 6 or later. Under *Settings, Web interface/API* an app password can be made; the ordinary password works too, unless two-step login is on. Without a password on the Pi-hole, leave the field empty.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Pi-hole** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Pi-hole**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password, or app password**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **DNS questions**
- **Blocked**
- **Share blocked** (%)
- **Different addresses**
- **Passed on**
- **Answered from memory**
- **Clients now**
- **Clients ever seen**
- **Addresses on the block lists**

### Switches

- **Blocking**

## Examples

Get a message when something is down.

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Pi-hole* also works with version 5, which is no longer developed, and shows whether an update is available. Turning blocking off for a number of minutes is left out: let an automation turn it on again.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Pi-hole** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
