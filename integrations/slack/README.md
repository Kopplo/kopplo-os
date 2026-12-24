# Slack

**In Home Assistant:** [Slack](https://www.home-assistant.io/integrations/slack/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can change:** Send to Slack (a text).

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

At api.slack.com/apps, make an app for your workspace, switch on **Incoming Webhooks**, add one for the channel, and copy the link. Keep it secret.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Compared with Home Assistant

Home Assistant uses a bot with a token, which can choose the channel, send files and tell your status. This one writes in one channel. Press **Add another** on its card for another.
