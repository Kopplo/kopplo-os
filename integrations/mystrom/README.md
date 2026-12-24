# myStrom Switch

myStrom Wi-Fi Switch: on, power, energy and temperature.

**In Home Assistant:** [myStrom](https://www.home-assistant.io/integrations/mystrom/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

myStrom Wi-Fi Switch.

## Prerequisites

Set the switch up on your Wi-Fi with the myStrom app first, and leave its local API on.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **myStrom Switch** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the switch**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Temperature** (°C)
- **Energy since it was plugged in** (kWh)

### Switches

- **On**

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local API as Home Assistant's *myStrom* integration. The bulbs and buttons are left out: a button can call the integration *Webhook*.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **myStrom Switch** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
