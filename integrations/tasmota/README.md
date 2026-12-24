# Tasmota

Plugs, switches and sensors with Tasmota firmware, read directly over the home network. No broker is needed.

**In Home Assistant:** [Tasmota](https://www.home-assistant.io/integrations/tasmota/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Prerequisites

Write the addresses of the devices, with commas between them, and their password if they have one.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tasmota** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Addresses, with commas between them (at most 8)**
- **Password of the devices, if they have one**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Voltage** (V)
- **Energy today** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Temperature DS18B20** (°C)

### Switches

- **Switch**

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Tasmota* integration needs an MQTT broker. This one asks the devices straight over HTTP, so no broker is needed; it asks at intervals. Switches, power and the common sensors are covered. Dimmers, colours and blinds are left out: with a broker, use *MQTT*.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tasmota** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
