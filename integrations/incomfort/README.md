# Intergas InComfort

Intergas boilers with an InComfort LAN2RF gateway: room and set temperature, boiler and hot water temperature, pressure, and what the boiler does.

**In Home Assistant:** [Intergas gateway](https://www.home-assistant.io/integrations/incomfort/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Intergas boilers with an InComfort LAN2RF gateway.

## Prerequisites

Find the gateway in your router. Newer ones ask for the user name *admin* and the password on the label.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Intergas InComfort** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the gateway**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name, when it has one**: The one you sign in with. Can be left empty.
- **Password**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Flow temperature** (°C)
- **Hot water** (°C)
- **Water pressure** (bar)
- **State**
- **Room temperature** (°C)

### Binary sensors

- **Fault**: on when something is wrong
- **Burns**: on while it runs
- **Pump**: on while it runs
- **Hot water runs**: on while it runs

### Numbers

- **Set temperature**: 5 to 30 °C

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Set temperature* a little
- **Afterwards** set it back

### Told when something is wrong

- **When** *Fault* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service and controls as Home Assistant's *Intergas gateway*, for the first boiler.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Intergas InComfort** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
