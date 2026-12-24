# Somfy TaHoma

Somfy TaHoma and Connexoon boxes at home: shutters, blinds, awnings, garage doors and gates, lamps, plugs, and sensors for temperature, light, doors, motion and smoke.

**In Home Assistant:** [Overkiz](https://www.home-assistant.io/integrations/overkiz/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Somfy TaHoma and Connexoon boxes at home.

## Prerequisites

Works with TaHoma, TaHoma switch and Connexoon. In the TaHoma app, open the menu of the box, tap the version number seven times to switch on **Developer mode**, and then make a token under Developer mode. Copy it here. Opening garage doors, gates and locks is not allowed until you switch it on in the settings of this integration.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Somfy TaHoma** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the TaHoma box**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Token**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.
- **Allow the hub to open garage doors, gates and locks**: Off from the start: then the hub can close but never open.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Temperature** (°C)

### Binary sensors

- **Closed**
- **Open**: on when open

### Switches

- **On**

### Numbers

- **Open**: 0 to 100 %
- **Tilt**: 0 to 100 %
- **Brightness**: 0 to 100 %

### Buttons

- **Open**
- **Close**
- **Stop**
- **Favourite position**

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Open* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local connection as Home Assistant's Overkiz integration, for the common devices. Left out are the cloud with Atlantic Cozytouch, Hitachi and others, alarms, heating by Somfy, and devices with the older radio RTS that do not tell where they are: for those only the buttons work, and only if the box reports a state.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Somfy TaHoma** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
