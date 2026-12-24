# Tailwind

Tailwind iQ3 garage door controllers at home: each door open or closed, locked out or not, and opening and closing when you allow it.

**In Home Assistant:** [Tailwind](https://www.home-assistant.io/integrations/tailwind/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Tailwind iQ3 garage door controllers at home.

## Prerequisites

The **Local Control Key** of six figures stands on your account's page at web.gotailwind.com. A garage door can hurt someone: opening is not allowed until you switch it on in the settings of this integration.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tailwind** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Tailwind**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Local control key**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.
- **Allow the hub to open the doors**: Off from the start: then the hub can close but never open.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Binary sensors

- **Locked out**: on when something is wrong
- **Night mode**

### Switches

- **Open**

### Numbers

- **Status light**: 0 to 100 %

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is wrong

- **When** *Locked out* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as in Home Assistant: up to three doors, locked out, and the brightness of the status light. The button that makes the box blink is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Local control key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tailwind** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
