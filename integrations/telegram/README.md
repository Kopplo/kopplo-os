# Telegram

Sends a message to you or a group in Telegram, from an automation or by hand.

**In Home Assistant:** [Telegram bot](https://www.home-assistant.io/integrations/telegram_bot/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

In Telegram, write to *@BotFather*, send `/newbot` and copy the token here. Then write anything to your new bot: the hub sends its messages to whoever writes first. For a group, type its number instead.

In an automation, choose the action *Change something*, then *Send a message*, and write the message.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Telegram** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Token of your bot**: Kept on the hub only, and never shown again.
- **Chat number, empty: who writes to the bot first**: Can be left empty.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send a message**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Home Assistant's *Telegram bot* integration also receives commands and sends pictures. This one only sends text.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Token of your bot* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Telegram** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
