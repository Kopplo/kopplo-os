# Bluetooth

Thermometers, door, motion and water sensors and buttons that call out their values over Bluetooth: Shelly BLU, BTHome, Ruuvi, Govee, SwitchBot, and Xiaomi with the free ATC software. The hub only listens. Put it within reach, or use an ESPHome device as a bridge.

**In Home Assistant:** [BTHome](https://www.home-assistant.io/integrations/bthome/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, changes come at once

## Supported devices

Thermometers, door, motion and water sensors and buttons that call out their values over Bluetooth.

## Prerequisites

1. Put the hub within some metres of the sensors. Farther away, an ESPHome device can read them and pass them on.
2. Let the sensor send once (press its button), so that it can be chosen from the list.
3. Xiaomi thermometers need the free ATC or pvvx software, because their own sends encrypted.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Bluetooth sensors** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Your devices, among those the hub has heard**: Can be left empty.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Temperature** (°C)
- **Humidity** (%)
- **Button**
- **Presses**
- **Light** (lx)
- **Rotation** (°)
- **Pressure** (hPa)
- **Voltage** (V)

### Binary sensors

- **Window**: on when open

This integration only reads. Nothing can be changed with it.

## Examples

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Window* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub keeps a connection open, and the device tells about changes at once. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

One package for what Home Assistant splits into *BTHome*, *Shelly* (BLU), *Ruuvi*, *Govee Bluetooth* and *SwitchBot Bluetooth*. The hub only listens and never connects, which spares the batteries. Devices that must be connected to, such as locks and curtains, and devices that encrypt what they send, are left out.

## Troubleshooting

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Bluetooth sensors** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
