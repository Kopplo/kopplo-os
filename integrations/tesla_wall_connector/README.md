# Tesla Wall Connector

Status, power, energy and temperatures from a third generation Tesla Wall Connector, over the home network.

**In Home Assistant:** [Tesla Wall Connector](https://www.home-assistant.io/integrations/tesla_wall_connector/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Prerequisites

The third generation Wall Connector with Wi-Fi. Find its address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tesla Wall Connector** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Wall Connector**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Energy this time** (kWh)
- **Charging current** (A)
- **Mains voltage** (V)
- **Mains frequency** (Hz)
- **Temperature of the handle** (°C)
- **Temperature of the circuit board** (°C)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Times charged**

### Binary sensors

- **Car connected**: on when plugged in
- **Charging**: on when there is power

This integration only reads. Nothing can be changed with it.

## Examples

See what the car takes beside the rest of the house, and get a message when it is full.

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Tesla Wall Connector* integration reads the same two addresses. Like there it is reading only: the Wall Connector has no way to change the current from outside.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tesla Wall Connector** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
