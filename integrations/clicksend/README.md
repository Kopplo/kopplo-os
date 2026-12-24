# ClickSend

Sends an SMS to a phone anywhere in the world with ClickSend.

**In Home Assistant:** [ClickSend SMS](https://www.home-assistant.io/integrations/clicksend/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

Make an account at clicksend.com and copy the API key. Every SMS costs money, so take care that an automation does not send many.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **ClickSend** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **User name**: The one you sign in with.
- **API key**: Kept on the hub only, and never shown again.
- **Phone number, such as +46701234567**

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send SMS**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

SMS to one number. For more numbers, press **Add another**. A sender name of your own is left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **ClickSend** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
