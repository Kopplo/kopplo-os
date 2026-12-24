# TP-Link Kasa plugs

TP-Link Kasa plugs, power strips and switches over the home network: on, power, energy, voltage and current.

**In Home Assistant:** [TP-Link Smart Home](https://www.home-assistant.io/integrations/tplink/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

TP-Link Kasa plugs, power strips and switches over the home network.

## Prerequisites

Set the plug up with the Kasa app. This is for plugs that answer on port 9999, such as HS100, HS110, HS300 and KP115 with older firmware.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **TP-Link Kasa plugs** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the plug**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Voltage** (V)
- **Current** (A)
- **Wi-Fi signal** (dBm)

### Switches

- **On**

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *TP-Link Smart Home* integration also covers Tapo and newer Kasa devices, which need a TP-Link login and another protocol. This one covers the plugs with the open local protocol. Bulbs are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **TP-Link Kasa plugs** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
