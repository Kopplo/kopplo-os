# Signal

Sends a message with Signal, through signal-cli-rest-api on a computer of your own.

**In Home Assistant:** [Signal Messenger](https://www.home-assistant.io/integrations/signal_messenger/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** At home and internet, only sends

## Prerequisites

Needs the program **signal-cli-rest-api** (bbernhard) on a computer of your own, with a phone number registered there. Home Assistant uses the same program.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Signal** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as http://192.168.1.50:8080**: With `http://` or `https://` in front, and the port if there is one.
- **Number that sends, such as +46701234567**
- **Numbers or groups that get it, with commas between**

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send with Signal**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

The same way as in Home Assistant. Pictures and reading of messages are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Signal** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
