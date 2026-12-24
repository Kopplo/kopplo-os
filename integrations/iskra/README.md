# Iskra

Iskra energy meters and smart gateways on the home network: power, voltage, current and power factor for each phase, and the energy counters.

**In Home Assistant:** [iskra](https://www.home-assistant.io/integrations/iskra/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

Iskra energy meters and smart gateways on the home network.

## Prerequisites

In the device's own page, switch on the REST API under its settings. For a smart gateway with several meters, write the number of the meter, counted from 0; add the integration's settings again for another.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Iskra** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Iskra device**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Number of the meter behind a gateway**: From -1 to 31, -1 from the start.
- **User name, when it has one**: The one you sign in with. Can be left empty.
- **Password**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power L1** (W)
- **Voltage L1** (V)
- **Current L1** (A)
- **Power factor L1**
- **Power** (W)
- **Frequency** (Hz)
- **Energy from the grid 1** (kWh)
- **Energy to the grid 2** (kWh)

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Look after the main fuse

- **When** *Current L1* is above 16 A for 30 seconds
- **Then** lower the car charger or turn off the water heater
- **Afterwards** turn it on again when there is room

### Notice what uses much

- **When** *Power L1* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same REST service as Home Assistant's *Iskra*, for the smart gateway SG and meters with a built-in network. That one also reads over Modbus.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Iskra** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
