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

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Texts**

- **Send to Matrix**

## Differences from Home Assistant

Home Assistant can also listen for commands, send pictures and join rooms. Encrypted rooms do not work here.
