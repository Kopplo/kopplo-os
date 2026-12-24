# Matrix

Sends a message to a room in Matrix, on any server: Element and others.

**In Home Assistant:** [Matrix](https://www.home-assistant.io/integrations/matrix/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** At home and internet, only sends

## Supported devices

Sends a message to a room in Matrix, on any server.

## Prerequisites

Make a user of its own for the hub, invite it to the room, and accept the invitation in an app. The access token stands in Element under Settings, Help and about, and the room's internal ID under the settings of the room, Advanced. The room must not be encrypted.

In an automation, choose the action *Change something*, then the text to send, and write the message.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Matrix** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as https://matrix.org**: With `http://` or `https://` in front, and the port if there is one.
- **Access token**: Kept on the hub only, and never shown again.
- **Room, such as !abc:matrix.org**

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send to Matrix**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Home Assistant can also listen for commands, send pictures and join rooms. Encrypted rooms do not work here.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Access token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Matrix** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
