**In Home Assistant:** [Discord](https://www.home-assistant.io/integrations/discord/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

In Discord, open the settings of the channel, **Integrations, Webhooks, New Webhook**, and copy the link. Keep it secret: everybody who has it can write in the channel.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Texts**

- **Send to Discord**

## Differences from Home Assistant

Home Assistant uses a bot, which can write in several channels and send pictures. A webhook is simpler and writes in one channel. Press **Add another** on its card for another channel.
