**In Home Assistant:** [Telegram bot](https://www.home-assistant.io/integrations/telegram_bot/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

In Telegram, write to *@BotFather*, send `/newbot` and copy the token here. Then write anything to your new bot: the hub sends its messages to whoever writes first. For a group, type its number instead.

In an automation, choose the action *Change something*, then *Send a message*, and write the message.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Texts**

- **Send a message**

## Differences from Home Assistant

Home Assistant's *Telegram bot* integration also receives commands and sends pictures. This one only sends text.
