# Belkin Wemo

Belkin Wemo plugs, switches, dimmers and Insight plugs at home. They keep working here although Belkin has closed its cloud.

**In Home Assistant:** [Belkin WeMo](https://www.home-assistant.io/integrations/wemo/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Prerequisites

The Wemo must already be on your Wi-Fi; Belkin's app can no longer add most of them. Give it a fixed address in the router. The port is mostly 49153, sometimes 49152, 49154 or 49155, and may change after a power cut.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Belkin Wemo** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Wemo**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `49153` from the start.
- **Kind**: One of: Plug or switch, Insight plug (measures power). `Plug or switch` from the start.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Energy today** (kWh)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **On today** (min)

### Switches

- **On**

### Numbers

- **Brightness**: 1 to 100 %

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Plugs, switches, dimmers and Insight plugs, as in Home Assistant. Left out are the humidifier, the coffee maker, lamps behind a Wemo Link, long presses, and finding the port by itself.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Belkin Wemo** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
