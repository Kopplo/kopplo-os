# Twilio SMS

Sends a text message (SMS) to any phone with Twilio. Each message costs money.

**In Home Assistant:** [Twilio SMS](https://www.home-assistant.io/integrations/twilio_sms/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

The Account SID and the Auth token stand on the first page of Twilio's console. Give the numbers with + and the country first. An automation that sends often can become expensive: send only when something changes.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Twilio SMS** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Account SID**
- **Auth token**: Kept on the hub only, and never shown again.
- **Number or name that sends**
- **Number that gets it, such as +46701234567**

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send an SMS**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Home Assistant can send to several numbers at once, and has calls as an integration of its own. Press **Add another** on its card for another number.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Auth token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Twilio SMS** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
