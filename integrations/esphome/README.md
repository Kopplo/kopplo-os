# ESPHome

Devices that run ESPHome, also those that pass on Modbus, Bluetooth or a heat pump's own bus. They tell every change by themselves, over the home network and encrypted. No cloud.

**In Home Assistant:** [ESPHome](https://www.home-assistant.io/integrations/esphome/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, read now and then

## Prerequisites

1. The device needs `api:` in its YAML, with an encryption key. Copy the key.
2. A device can be connected to this hub and to Home Assistant at the same time.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **ESPHome** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Addresses, with commas between them (at most 8)**
- **Encryption key from the device's YAML (api, encryption, key). With several keys: in the same order as the addresses, commas between them, and - for a device without one**: Kept on the hub only, and never shown again. Can be left empty.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Supply temperature** (°C)
- **Outdoor** (°C)
- **State**
- **Room temperature** (°C)

### Binary sensors

- **Door**: on when open

### Switches

- **Fan**
- **Lamp**
- **Pump**

### Numbers

- **Blind position**: 0 to 100 %
- **Fan speed**: 1 to 3
- **Lamp brightness**: 1 to 100 %
- **Room set to**: 5 to 30 °C
- **Curve**: -10 to 10

### Selects

- **Blind**: Open, Close, Stop
- **Room mode**: Off, Heat
- **Program**: Auto, Away

### Buttons

- **Restart**

## Examples

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Door* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values at a pace that suits it. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same native API as Home Assistant's *ESPHome* integration, encrypted, so devices that you already have work unchanged: sensors, switches, numbers, selects, buttons, lights and climate. Cameras, voice assistants, media players and updating the devices are left out. An ESPHome device can also pass on Bluetooth sensors that the hub is too far away from, as ordinary values.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **ESPHome** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
