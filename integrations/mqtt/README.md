# MQTT

Devices that announce themselves over MQTT the way Home Assistant understands, such as Zigbee devices through Zigbee2MQTT, Z-Wave through Z-Wave JS UI, and many meters and home-made ones. Needs an MQTT broker on the home network.

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, read now and then

## Prerequisites

1. You need an MQTT broker, such as Mosquitto, on a computer, a NAS or in the router. The hub is not a broker itself.
2. In Zigbee2MQTT, switch on the Home Assistant integration in its settings, so that it announces the devices.
3. With many devices, choose which to bring in with the words in the settings: every value takes memory.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **MQTT** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the MQTT broker**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `1883` from the start.
- **Username, if the broker wants one**: Can be left empty.
- **Password**: Kept on the hub only, and never shown again. Can be left empty.
- **Only devices with one of these words in the name, with commas between them. Empty: all**: Can be left empty.
- **Discovery prefix**: `homeassistant` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Battery** (%)
- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Soil** (%)
- **Away**
- **State**

### Binary sensors

- **Door**: on when open

### Switches

- **Switch**
- **Light**
- **Fan**

### Numbers

- **Countdown**: 0 to 43200 s
- **Light brightness**: 1 to 100 %
- **Cover position**: 0 to 100 %
- **Set to**: 5 to 30 °C
- **Fan speed**: 1 to 100 %

### Selects

- **Power outage memory**: on, off, restore
- **Cover**: Open, Close, Stop
- **Mode**: Off, Heat
- **Lock**: Lock, Unlock

### Buttons

- **Water now**

## Examples

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Door* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values at a pace that suits it. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same discovery as Home Assistant's *MQTT* integration, so what announces itself there does so here: sensors, switches, lights, numbers, selects, buttons, locks, covers and climate. Templates in Jinja are understood in their common forms only. Cameras, vacuum cleaners, alarm panels and devices written by hand in YAML are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **MQTT** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
