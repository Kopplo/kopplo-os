# YouLess

YouLess LS110 and LS120 energy meters: power, energy bought and sold, gas and water.

**In Home Assistant:** [YouLess](https://www.home-assistant.io/integrations/youless/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

YouLess LS110 and LS120 energy meters.

## Prerequisites

Works with the LS120 and with an LS110 that has firmware 1.4 or later. A password on the YouLess has to be off.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **YouLess** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the YouLess**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 10 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power from the grid** (W)
- **Energy bought, low tariff** (kWh). It counts up, for the use of a day or a month.
- **Energy bought, normal tariff** (kWh). It counts up, for the use of a day or a month.
- **Energy sold, low tariff** (kWh). It counts up, for the use of a day or a month.
- **Energy sold, normal tariff** (kWh). It counts up, for the use of a day or a month.
- **Gas in total** (m³)
- **Water in total** (m³)
- **Power, extra meter** (W)
- **Energy, extra meter** (kWh)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Power, phase 1 to 3** (W)
- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Look after the main fuse

- **When** *Current, phase 1 to 3* is above 16 A for 30 seconds
- **Then** lower the car charger or turn off the water heater
- **Afterwards** turn it on again when there is room

### Notice what uses much

- **When** *Power from the grid* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 10 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *YouLess* integration reads the same values.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **YouLess** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
