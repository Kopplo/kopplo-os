# Philips Hue

Lights, motion, temperature and dimmer batteries from a Philips Hue Bridge, over the home network. The hub pairs when you press the button on the bridge.

**In Home Assistant:** [Philips Hue](https://www.home-assistant.io/integrations/hue/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Lights  
**Reached:** At home, read now and then

## Prerequisites

Add the integration, then press the round button on the bridge within the time shown.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Philips Hue** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the bridge**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 3 to 3600, 10 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Battery** (%)

### Binary sensors

- **Motion**: on when something moves

### Switches

- **Light**

### Numbers

- **Brightness**: 1 to 100 %

## Examples

Light up at sunset, or when a door opens.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Light when somebody comes

- **When** *Motion* turns on, and the sun is down
- **Then** turn on a light
- **Afterwards** turn it off when nothing has moved for 5 minutes

### Light at dusk

- **When** the sun sets
- **Then** turn on *Light*
- **Afterwards** turn it off at 23:00

## Data updates

The hub asks the device for new values every 10 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Philips Hue* integration uses the bridge's newer API, which tells changes by itself; this one uses the older one and asks at intervals. Lights can be switched and dimmed. Colours, scenes and rooms are left out, and presses on a dimmer or button come too late to be useful: let the bridge handle them.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Philips Hue** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
