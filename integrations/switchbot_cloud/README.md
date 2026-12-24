# SwitchBot

SwitchBot devices through the SwitchBot hub and cloud: Bot, curtains, blinds, plugs, lamps, meters, motion and door sensors, leak sensors, locks, vacuums, and remotes taught to the hub.

**In Home Assistant:** [SwitchBot Cloud](https://www.home-assistant.io/integrations/switchbot_cloud/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** Internet, read now and then

## Prerequisites

You need a SwitchBot hub, and **Cloud Services** switched on for each device. In the SwitchBot app: Profile, Preferences, About, tap the version ten times, then **Developer Options** gives the token and the secret. Unlocking is not allowed until you switch it on in the settings of this integration.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **SwitchBot** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Token**: Kept on the hub only, and never shown again.
- **Client secret**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 120 to 3600, 600 from the start.
- **Allow the hub to unlock locks**: Off from the start: then the hub can lock but never unlock.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)
- **Battery** (%)
- **Voltage** (V)
- **Power** (W)
- **Current** (A)
- **State**

### Binary sensors

- **Open**: on when open
- **Stuck**: on when something is wrong
- **Door open**: on when open

### Switches

- **On**
- **Locked**

### Numbers

- **Open**: 0 to 100 %
- **Brightness**: 1 to 100 %
- **Colour temperature**: 2700 to 6500 K

### Buttons

- **On**
- **Off**
- **Stop**
- **Start**
- **Back to the dock**

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Open* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Told when something is wrong

- **When** *Stuck* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 600 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Most of what Home Assistant's SwitchBot Cloud does: sensors, plugs, relays, curtains, roller shades, locks, lamps, Bot, vacuums and on and off of taught remotes. Left out are the settings of humidifiers, air purifiers and fans beyond on and off, blinds that tilt, temperature of air conditioners by remote, and pictures. SwitchBot meters also work without the cloud through the Bluetooth integration.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Token* and *Client secret* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **SwitchBot** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
