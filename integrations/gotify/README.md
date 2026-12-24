# Gotify

Sends a notification through your own Gotify server.

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** At home and internet, only sends

## Prerequisites

In Gotify, make an application under **Apps** and copy its token.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Gotify** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as https://gotify.example.org**: With `http://` or `https://` in front, and the port if there is one.
- **Token of the application**: Kept on the hub only, and never shown again.
- **Title**: `Kopplo OS` from the start.
- **Priority, 0 to 10**: From 0 to 10, 5 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send with Gotify**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Home Assistant has no integration of its own for Gotify; people use its RESTful notifications for it. This does the same without settings in files.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Token of the application* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Gotify** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
