# Netdata

A computer watched by Netdata: processor, memory, load, disk, network and alarms.

**In Home Assistant:** [Netdata](https://www.home-assistant.io/integrations/netdata/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home and internet, read now and then

## Supported devices

A computer watched by Netdata.

## Prerequisites

No login is used. For another disk than the first, write its name as in Netdata's address, such as `_home`.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Netdata** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as http://192.168.1.50:19999**: With `http://` or `https://` in front, and the port if there is one.
- **Disk to show**: `_` from the start.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Processor** (%)
- **Memory** (%)
- **Load, 5 minutes**
- **Disk used** (%)
- **Disk free** (GB)
- **Received** (Mbit/s)
- **Sent** (Mbit/s)
- **Critical alarms**
- **Warnings**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something is down.

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's own is set up by hand with chosen values; this one shows the most useful ones by itself.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Netdata** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
