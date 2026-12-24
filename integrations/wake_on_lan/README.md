# Wake on LAN

Wakes computers, NAS and televisions that sleep, over the network. One button for each.

**In Home Assistant:** [Wake on LAN](https://www.home-assistant.io/integrations/wake_on_lan/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Prerequisites

Turn on *Wake on LAN* in the computer's BIOS and in its network card. The computer has to be connected by cable, or have a Wi-Fi card that can do it. The MAC address stands in the router's list.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Wake on LAN** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Devices, such as Office computer = AA:BB:CC:DD:EE:FF, with commas between**
- **Address of any device at home, such as the router**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Buttons

- **Office computer**

## Data updates

The hub asks the device for new values at a pace that suits it. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Wake on LAN* has the same button. Its switch that also asks whether the computer runs is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Wake on LAN** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
