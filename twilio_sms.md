**In Home Assistant:** [Twilio SMS](https://www.home-assistant.io/integrations/twilio_sms/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

The Account SID and the Auth token stand on the first page of Twilio's console. Give the numbers with + and the country first. An automation that sends often can become expensive: send only when something changes.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Texts**

- **Send an SMS**

## Differences from Home Assistant

Home Assistant can send to several numbers at once, and has calls as an integration of its own. Press **Add another** on its card for another number.
