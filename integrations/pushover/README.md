# Pushover

Sends a notification to your phone with Pushover.

**In Home Assistant:** [Pushover](https://www.home-assistant.io/integrations/pushover/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

Make an account at pushover.net, copy the user key, and make an application there for its token.

In an automation, choose the action *Change something*, then *Send to the phone*, and write the message.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Pushover** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Your user key**: Kept on the hub only, and never shown again.
- **Token of your application**: Kept on the hub only, and never shown again.
- **Title**: `Kopplo OS` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send to the phone**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Home Assistant's *Pushover* integration also has priority, sounds and pictures. This one only sends text.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Your user key* and *Token of your application* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Pushover** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
