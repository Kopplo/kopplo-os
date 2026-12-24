# APC UPS (apcupsd)

APC uninterruptible power supplies through the program apcupsd: status, battery, load, time left and voltages.

**In Home Assistant:** [APC UPS Daemon](https://www.home-assistant.io/integrations/apcupsd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

APC uninterruptible power supplies through the program apcupsd.

## Prerequisites

In `apcupsd.conf` on the computer the UPS is connected to: `NETSERVER on`, `NISIP 0.0.0.0`, and port 3551 open.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **APC UPS (apcupsd)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the computer with apcupsd**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `3551` from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Load** (%)
- **Time left** (min)
- **Battery** (%)
- **Voltage in** (V)
- **Times on battery**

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

Home Assistant's *APC UPS Daemon* shows about 50 values, many of them settings of the UPS. Here are those that change. Both only read.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **APC UPS (apcupsd)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
