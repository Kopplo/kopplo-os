# Libre Hardware Monitor

A Windows computer with Libre Hardware Monitor or Open Hardware Monitor: temperatures, loads, power and fans.

**In Home Assistant:** [Libre Hardware Monitor](https://www.home-assistant.io/integrations/libre_hardware_monitor/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home and internet, read now and then

## Supported devices

A Windows computer with Libre Hardware Monitor or Open Hardware Monitor.

## Prerequisites

Start the program's web server: Options, Remote Web Server, Run. Allow port 8085 in the firewall of Windows, and let the program start with Windows.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Libre Hardware Monitor** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as http://192.168.1.50:8085**: With `http://` or `https://` in front, and the port if there is one.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **CPU** (°C)
- **System** (°C)
- **CPU Fan** (rpm)
- **Pump Fan** (rpm)
- **Package** (W)
- **Core (Tctl/Tdie)** (°C)
- **CPU Total load** (%)
- **GPU Package** (W)
- **GPU Core** (°C)
- **GPU Hot Spot** (°C)
- **GPU Core load** (%)
- **GPU Memory Controller load** (%)
- **GPU Video Engine load** (%)
- **GPU Fan 1 to 2** (rpm)

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something is down.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Too warm

- **When** *CPU* is above 70 °C for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Temperatures, loads, power and fans. Voltages and clocks are left out. It works for Open Hardware Monitor too, which is an integration of its own there.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Libre Hardware Monitor** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
