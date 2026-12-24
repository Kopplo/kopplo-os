# LIFX

LIFX lamps and strips at home, without the cloud: on and off, brightness, colour temperature and colour.

**In Home Assistant:** [LIFX](https://www.home-assistant.io/integrations/lifx/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Lights  
**Reached:** At home, changes come at once

## Supported devices

LIFX lamps and strips at home, without the cloud.

## Prerequisites

Connect the lamp to your Wi-Fi with the LIFX app, and give it a fixed address in the router. Add this integration once for each lamp.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **LIFX** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the lamp**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Switches

- **On**

### Numbers

- **Brightness**: 1 to 100 %
- **Colour temperature**: 1500 to 9000 K
- **Colour**: 0 to 359 °
- **Strength of the colour**: 0 to 100 %

## Examples

Light up at sunset, or when a door opens.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Light at dusk

- **When** the sun sets
- **Then** turn on *On*
- **Afterwards** turn it off at 23:00

## Data updates

The hub keeps a connection open, and the device tells about changes at once. To be sure, it also asks every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

On and off, brightness, colour temperature and colour, as in Home Assistant. Left out are effects, single zones of strips and tiles, cleaning light (HEV), infrared, and finding lamps by itself.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **LIFX** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
