# Alpha 2 floor heating

Möhlenhoff Alpha 2 floor heating, also sold as Jaga, Hora and others: temperature and set temperature of each room, day, night or automatic, how open the valves are, and cooling.

**In Home Assistant:** [Möhlenhoff Alpha 2](https://www.home-assistant.io/integrations/moehlenhoff_alpha2/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Möhlenhoff Alpha 2 floor heating, also sold as Jaga, Hora and others.

## Prerequisites

The base must be connected with a network cable; the version with network is called EZR or Alpha IP with Ethernet. It has no password at home, so keep it away from the internet. Cooling can only be changed when the base is set up for heating and cooling.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Alpha 2 floor heating** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Alpha 2 base**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Valve open** (%)

### Binary sensors

- **Battery low**: on when it is low

### Switches

- **Cooling**

### Numbers

- **Set temperature**: 5 to 30 °C

### Selects

- **Mode**: Automatic, Day, Night

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Set temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as in Home Assistant: rooms with set temperature and mode, valves, batteries of the room units and the switch for cooling. Setting the clock of the base is left out, since it takes the time from the internet.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Alpha 2 floor heating** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
