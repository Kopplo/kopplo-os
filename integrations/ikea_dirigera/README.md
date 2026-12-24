# IKEA DIRIGERA

Everything on IKEA's DIRIGERA hub: lights, plugs, blinds, air purifiers and sensors for temperature, air, motion, doors and leaks.

**In Home Assistant:** [dirigera_platform](https://github.com/sanjoyg/dirigera_platform), from the community  
**Compared with:** the version of December 2026 (`3743cc6`)  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Everything on IKEA's DIRIGERA hub.

## Prerequisites

Add the integration with the address of the hub. When the status asks for it, press the round button under the DIRIGERA hub once. The hub then gives a key, which is kept.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **IKEA DIRIGERA** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the DIRIGERA hub**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Temperature** (°C)
- **Humidity** (%)
- **PM2.5** (µg/m³)
- **VOC index**
- **Battery** (%)

### Binary sensors

- **Open**: on when open
- **Change the filter**: on when something is wrong

### Switches

- **Light**
- **On**

### Numbers

- **Brightness**: 1 to 100 %
- **Colour temperature**: 2202 to 4000 K
- **Closed**: 0 to 100 %

### Selects

- **Fan**: Off, Low, Medium, High, Automatic

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Open* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Told when something is wrong

- **When** *Change the filter* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration for DIRIGERA; people use the community's *dirigera_platform*, HomeKit or Matter. This one asks the same local API as the community's. Colours, scenes and remote controls are left out. The older TRÅDFRI gateway speaks another protocol and is not covered.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **IKEA DIRIGERA** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
