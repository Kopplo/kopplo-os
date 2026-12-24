# OpenGarage

OpenGarage controllers: is the door open, is a car there, distance, temperature, and opening and closing when you allow it.

**In Home Assistant:** [OpenGarage](https://www.home-assistant.io/integrations/opengarage/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

OpenGarage controllers.

## Prerequisites

The device key is the one you use on the page of the OpenGarage; change it from the factory's. A garage door can hurt someone: opening is not allowed until you switch it on in the settings of this integration, and the beeping before it closes should stay on.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **OpenGarage** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the OpenGarage**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Device key**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.
- **Allow the hub to open the door**: Off from the start: then the hub can close but never open.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Distance** (cm)
- **Temperature** (°C)
- **Humidity** (%)
- **Wi-Fi signal** (dBm)

### Binary sensors

- **Car is there**: on when somebody is there

### Switches

- **Door open**

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Light when somebody comes

- **When** *Car is there* turns on, and the sun is down
- **Then** turn on a light
- **Afterwards** turn it off when nothing has moved for 5 minutes

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as in Home Assistant: the door, whether a car is there, distance, temperature, humidity and signal. The button for restarting is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Device key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **OpenGarage** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
