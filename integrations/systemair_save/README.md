# Systemair SAVE

Temperatures, fans, heat recovery, filter and alarms from a Systemair SAVE ventilation unit (VTR, VSR, VTC) with Modbus over the network. Reads only.

**In Home Assistant:** [systemair](https://github.com/AN3Orik/systemair), from the community  
**Compared with:** version 1.0.37 (`03b100d`)  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Prerequisites

1. For VTR, VSR and VTC units with the access module (IAM) or a Modbus gateway on the home network.
2. Give it a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Systemair SAVE** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the ventilation unit or its Modbus gateway**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the unit**: The number of the device on Modbus. Change it only when the device has another one. From 1 to 247, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Set temperature** (°C)
- **Humidity in the extract air** (%)
- **Mode**
- **Supply fan** (%)
- **Extract fan** (%)
- **Heat recovery** (%)
- **Days until the filter change** (d)

### Binary sensors

- **Alarm**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Examples

Follow the air and its temperatures in the history.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Dry the bathroom

- **When** *Humidity in the extract air* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

### Told when something is wrong

- **When** *Alarm* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Systemair* reads the same registers and can also change the mode, the fan and the temperature. This one is reading only for now.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Systemair SAVE** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
