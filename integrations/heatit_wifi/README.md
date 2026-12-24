# Heatit WiFi6 thermostat

Heatit WiFi6 floor heating thermostats over the home network: temperatures, wanted temperature, mode, power and energy.

**In Home Assistant:** [heatit_wifi6](https://github.com/mattik-gh/heatit_wifi6), from the community  
**Compared with:** version 2.1.0 (`b4d7bc8`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Heatit WiFi6 floor heating thermostats over the home network.

## Prerequisites

The WiFi6 thermostat must be on the same network as the hub. Give it a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Heatit WiFi6 thermostat** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the thermostat**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Room** (°C)
- **Floor** (°C)
- **External sensor** (°C)
- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.

### Numbers

- **Wanted temperature**: 5 to 35 °C
- **Eco temperature**: 5 to 35 °C

### Selects

- **Mode**: Off, Heat, Cool, Eco

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Mode* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *Heatit WiFi6* asks the same address on the thermostat. Heatit's Z-Wave and Zigbee thermostats need a bridge: use the integration *MQTT* with Zigbee2MQTT or Z-Wave JS UI.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Heatit WiFi6 thermostat** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
