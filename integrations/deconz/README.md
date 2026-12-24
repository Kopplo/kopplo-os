# deCONZ

Zigbee devices of a deCONZ or Phoscon gateway (ConBee, RaspBee): lights, plugs, covers, sensors, buttons, thermostats and groups.

**In Home Assistant:** [deCONZ](https://www.home-assistant.io/integrations/deconz/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, changes come at once

## Supported devices

Zigbee devices of a deCONZ or Phoscon gateway (ConBee, RaspBee).

## Prerequisites

Add the integration, then open Phoscon, **Settings, Gateway, Advanced**, and press **Authenticate app** within a minute. The gateway keeps its own list of devices: new ones are added in Phoscon.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **deCONZ** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the gateway**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `80` from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.
- **Allow unlocking**: Off from the start: then the hub can lock but never unlock.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Light** (lx)
- **Battery** (%)
- **Temperature** (°C)
- **Valve** (%)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Humidity** (%)

### Switches

- **Light**
- **Locked**
- **Child lock**
- **Any light on**

### Numbers

- **Brightness**: 1 to 100 %
- **Colour of white**: 2000 to 6500 K
- **Position**: 0 to 100 %
- **Wanted temperature**: 5 to 35 °C

### Selects

- **Mode**: off, auto, heat, cool
- **Scene**: Evening

### Buttons

- **Stop**

### Texts

- **Button**

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub keeps a connection open, and the device tells about changes at once. To be sure, it also asks every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same devices by the same way, and changes come at once. Buttons show the number of the last press, such as 1002, which an automation can use. Colours, sirens, fans and the alarm panel are left out. Home Assistant also has *ZHA* and *Zigbee2MQTT*; Zigbee2MQTT works with this hub through the MQTT integration.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **deCONZ** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
