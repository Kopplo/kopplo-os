# Airobot

Airobot smart thermostats for floor heating: temperature of air and floor, humidity, CO2, set temperatures, home or away, boost and child lock.

**In Home Assistant:** [Airobot](https://www.home-assistant.io/integrations/airobot/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Airobot smart thermostats for floor heating.

## Prerequisites

On the thermostat: *Settings, Mobile app, Connection to the local network*, switch on the local API. The device ID and the password are shown on the screen.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Airobot** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the thermostat**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Device ID**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Air temperature** (°C)
- **Humidity** (%)
- **Hours of heating** (h)
- **Error code**

### Binary sensors

- **Heating**: on when it is too hot
- **Open window**: on when open

### Switches

- **Boost**
- **Child lock**

### Numbers

- **Set temperature at home**: 5 to 35 °C
- **Set temperature when away**: 5 to 35 °C
- **Slack around the set temperature**: 0 to 0.5 °C

### Selects

- **Home or away**: Home, Away

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Open window* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Set temperature at home* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local service and controls as Home Assistant's *Airobot*.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Airobot** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
