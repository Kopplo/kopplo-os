# Refoss

Refoss energy monitors and smart plugs on the home network: power, current, voltage and energy of each channel, and on and off.

**In Home Assistant:** [Refoss](https://www.home-assistant.io/integrations/refoss/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

Refoss energy monitors and smart plugs on the home network.

## Prerequisites

Set the device up in Refoss' app first, then give it a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Refoss** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Refoss device**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power 1** (W)
- **Current 1** (A)
- **Voltage 1** (V)
- **Energy this month 1** (kWh)
- **Power factor 1**

### Switches

- **On**

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Look after the main fuse

- **When** *Current 1* is above 16 A for 30 seconds
- **Then** lower the car charger or turn off the water heater
- **Afterwards** turn it on again when there is room

### Notice what uses much

- **When** *Power 1* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local language as Home Assistant's *Refoss*, for the models that it knows, such as EM06, EM16 and the plugs R10 and R11. The numbers are sent by the device in thousandths.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Refoss** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
