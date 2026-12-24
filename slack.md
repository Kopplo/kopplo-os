**In Home Assistant:** [Slack](https://www.home-assistant.io/integrations/slack/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

At api.slack.com/apps, make an app for your workspace, switch on **Incoming Webhooks**, add one for the channel, and copy the link. Keep it secret.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Texts**

- **Send to Slack**

## Differences from Home Assistant

Home Assistant uses a bot with a token, which can choose the channel, send files and tell your status. This one writes in one channel. Press **Add another** on its card for another.
