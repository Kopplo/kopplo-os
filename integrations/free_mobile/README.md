# Free Mobile

Sends an SMS to your own phone, free of charge, when you are a customer of Free Mobile in France.

**In Home Assistant:** [Free Mobile](https://www.home-assistant.io/integrations/free_mobile/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

Switch on *Notifications par SMS* among the options in your account at Free Mobile, and copy the key it gives.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Free Mobile** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Customer number**: The one you sign in with.
- **Key for messages**: Kept on the hub only, and never shown again.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send SMS**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

The same.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Key for messages* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Free Mobile** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
