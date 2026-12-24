# IOmeter

IOmeter, the reader for German electricity meters: energy bought and sold, power now and for each phase, and the battery of the reading head. Everything at home, without the cloud.

**In Home Assistant:** [IOmeter](https://www.home-assistant.io/integrations/iometer/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

IOmeter, the reader for German electricity meters.

## Prerequisites

The bridge and the reading head are set up with IOmeter's app. The electricity company gives a PIN for the meter; without it many meters show only the total energy and not the power. Give the bridge a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **IOmeter** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the IOmeter bridge**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 10 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy bought, tariff 1 to 2** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Power** (W)
- **Power, phase 1 to 3** (W)
- **Battery of the reading head** (%)

### Binary sensors

- **Reading head in contact**: on while connected
- **Reading head sits on the meter**
- **PIN of the meter entered**

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Notice what uses much

- **When** *Power* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Told when a battery runs low

- **When** *Battery of the reading head* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 10 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values as in Home Assistant: energy bought and sold, with the two tariffs, power for all and each phase, battery and contact of the reading head. `grid` is minus when electricity is sold.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **IOmeter** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
