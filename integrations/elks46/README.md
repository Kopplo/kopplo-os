# 46elks SMS

Sends a text message (SMS) with the Swedish service 46elks. Each message costs money.

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

Make an account at 46elks.com; the API username and password stand on your page there. The name of the sender has only letters and digits and begins with a letter. An automation that sends often can become expensive.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **46elks SMS** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API username**
- **API password**: Kept on the hub only, and never shown again.
- **Name that sends, at most 11 letters**: `Kopplo` from the start.
- **Number that gets it, such as +46701234567**

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send an SMS**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Home Assistant has no integration for 46elks.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **46elks SMS** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
