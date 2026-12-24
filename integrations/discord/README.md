# Discord

Sends a message to a channel in Discord, through a webhook.

**In Home Assistant:** [Discord](https://www.home-assistant.io/integrations/discord/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

In Discord, open the settings of the channel, **Integrations, Webhooks, New Webhook**, and copy the link. Keep it secret: everybody who has it can write in the channel.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Discord** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Webhook link**: Kept on the hub only, and never shown again.
- **Name of the sender**: `Kopplo OS` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send to Discord**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Home Assistant uses a bot, which can write in several channels and send pictures. A webhook is simpler and writes in one channel. Press **Add another** on its card for another channel.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Webhook link* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Discord** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
