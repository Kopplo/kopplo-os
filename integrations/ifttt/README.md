# IFTTT

Starts an applet at IFTTT when something happens at home, with a text of your choice.

**In Home Assistant:** [IFTTT](https://www.home-assistant.io/integrations/ifttt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

Add the service *Webhooks* at ifttt.com, copy its key, and make an applet with *Receive a web request* and the event name you write here. The text is *Value1*.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **IFTTT** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Key from the Webhooks service**: Kept on the hub only, and never shown again.
- **Event name**: `kopplo` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send to IFTTT**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Starting an applet with one text. Events that come from IFTTT to the hub are made with the integration **Webhook**.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Key from the Webhooks service* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **IFTTT** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
