# IoTaWatt

IoTaWatt energy monitor: power and today's energy for every circuit.

**In Home Assistant:** [IoTaWatt](https://www.home-assistant.io/integrations/iotawatt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

IoTaWatt energy monitor.

## Prerequisites

Give each circuit a name with letters and digits in the IoTaWatt's settings. A login on the IoTaWatt has to be off.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **IoTaWatt** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the IoTaWatt**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Main: power** (W)
- **Heat pump: power** (W)
- **Main: energy today** (kWh)
- **Heat pump: energy today** (kWh)

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Notice what uses much

- **When** *Main: power* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *IoTaWatt* integration uses the same questions. Voltage and frequency are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **IoTaWatt** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
