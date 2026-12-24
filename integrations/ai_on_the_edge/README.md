# AI on the edge (meter camera)

Reads an old water, gas or electricity meter with a small camera and the open project AI-on-the-edge-device: the reading and how fast it moves.

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Water  
**Reached:** At home, read now and then

## Supported devices

Reads an old water, gas or electricity meter with a small camera and the open project AI-on-the-edge-device.

## Prerequisites

The camera has to be set up and read the numbers right on its own page first (github.com/jomjol/AI-on-the-edge-device). Give it a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **AI on the edge (meter camera)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the camera**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **The meter is for**: One of: water, gas, electricity. `water` from the start.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 120 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Meter reading** (m³)
- **Change per minute** (m³/min)

### Binary sensors

- **Read well**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when water runs that should not.

## Data updates

The hub asks the device for new values every 120 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

In Home Assistant the camera is usually connected through MQTT and announces itself. With a broker at home the integration *MQTT* does the same here; this one needs none.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **AI on the edge (meter camera)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
