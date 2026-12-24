# Fully Kiosk Browser

A tablet on the wall with Fully Kiosk Browser: screen, brightness, battery, screensaver, page, spoken messages and more.

**In Home Assistant:** [Fully Kiosk Browser](https://www.home-assistant.io/integrations/fully_kiosk/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, read now and then

## Supported devices

A tablet on the wall with Fully Kiosk Browser.

## Prerequisites

Switch on **Remote Administration (PLUS)** in the app, give it a password, and allow it from the local network. It needs the Plus license.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Fully Kiosk Browser** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the tablet**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Remote administration password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Battery temperature** (°C)
- **Free storage** (GB)
- **Free memory** (MB)
- **App in front**
- **Page shown**

### Binary sensors

- **Charging**: on while it charges
- **Kiosk mode**

### Switches

- **Screen**
- **Screensaver**

### Numbers

- **Brightness**: 0 to 255

### Buttons

- **Start page**
- **Bring to front**
- **Restart the app**

### Texts

- **Go to page**
- **Say**

## Examples

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The most used values and commands. The camera, playing sounds, screenshots and restarting the tablet are left out. The hub's own page can be shown on such a tablet.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Remote administration password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Fully Kiosk Browser** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
