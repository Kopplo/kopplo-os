# P1 Monitor

A meter read by the program P1 Monitor (ztatz.nl): power, energy, gas, phases and water.

**In Home Assistant:** [P1 Monitor](https://www.home-assistant.io/integrations/p1_monitor/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

A meter read by the program P1 Monitor (ztatz.nl).

## Prerequisites

For the free program P1 Monitor on a Raspberry Pi or a server. With a reader from HomeWizard, SlimmeLezer or similar, use the integration for that instead.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **P1 Monitor** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of P1 Monitor**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `80` from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power from the grid** (W)
- **Bought in total** (kWh). It counts up, for the use of a day or a month.
- **Sold in total** (kWh). It counts up, for the use of a day or a month.
- **Tariff now**
- **Gas** (m³)
- **Power, phase 1 to 3** (kW)
- **Sold now, phase 1 to 3** (kW)
- **Current 1 to 3** (A)
- **Voltage 1 to 3** (V)
- **Water in total** (m³)
- **Water today** (L)

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Look after the main fuse

- **When** *Current 1 to 3* is above 16 A for 30 seconds
- **Then** lower the car charger or turn off the water heater
- **Afterwards** turn it on again when there is room

### Notice what uses much

- **When** *Power from the grid* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values. Your prices in the program are left out: use an energy price here.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **P1 Monitor** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
