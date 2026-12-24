# Pushsafer

Sends a notification to phones and browsers with Pushsafer.

**In Home Assistant:** [Pushsafer](https://www.home-assistant.io/integrations/pushsafer/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

Make an account at pushsafer.com, install the app and copy the private key.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Pushsafer** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Pushsafer key**: Kept on the hub only, and never shown again.
- **Device or group, or leave empty for all**: Can be left empty.
- **Title**: `Home` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send with Pushsafer**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Text, title and device. Sound, icon, colour and pictures are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Pushsafer key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Pushsafer** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
