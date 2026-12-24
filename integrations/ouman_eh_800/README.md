# Ouman EH-800

The Ouman EH-800 heating controller, common in Finland: outside, flow and room temperature, valve, heating curve, how it runs, and home or away.

**In Home Assistant:** [Ouman EH-800](https://www.home-assistant.io/integrations/ouman_eh_800/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

The Ouman EH-800 heating controller, common in Finland.

## Prerequisites

The user name and the password are those of the controller's own web page. Reading works without them; changes need them.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Ouman EH-800** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Ouman**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outside temperature** (°C)
- **Flow temperature** (°C)
- **Flow temperature wanted** (°C)
- **Valve** (%)
- **State**

### Numbers

- **Fine adjustment**: -4 to 4 °C
- **Lowest flow temperature**: 5 to 95 °C
- **Highest flow temperature**: 5 to 95 °C
- **Curve at -20 °C**: 0 to 99 °C
- **Curve at 0 °C**: 0 to 99 °C
- **Curve at 20 °C**: 0 to 99 °C

### Selects

- **Runs**: Automatic, Normal temperature, Lower temperature, Much lower temperature, Off
- **Home or away**: Home, Away, Off

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Lowest flow temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local service as Home Assistant's *Ouman EH-800*, for heating circuit 1 with a curve of three points. The second circuit, the relay and the curve of five points are not here.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Ouman EH-800** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
