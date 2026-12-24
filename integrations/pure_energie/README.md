# Pure Energie

The SmartBridge from Pure Energie on a Dutch meter: power now and energy bought and sold.

**In Home Assistant:** [Pure Energie](https://www.home-assistant.io/integrations/pure_energie/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

The SmartBridge from Pure Energie on a Dutch meter.

## Prerequisites

For the SmartBridge (SBWF3102) that Pure Energie gives its customers.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Pure Energie** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the SmartBridge**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power from the grid** (W)
- **Bought in total** (kWh). It counts up, for the use of a day or a month.
- **Sold in total** (kWh). It counts up, for the use of a day or a month.

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Notice what uses much

- **When** *Power from the grid* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Pure Energie** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
