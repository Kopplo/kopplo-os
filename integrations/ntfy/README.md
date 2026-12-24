# ntfy

Sends a notification to your phone with ntfy: free, without an account, also with your own server.

**In Home Assistant:** [ntfy](https://www.home-assistant.io/integrations/ntfy/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** Internet, only sends

## Prerequisites

Install the app *ntfy* on the phone, add a topic with a long name that nobody can guess, and type the same name here. Everybody who knows the name can read the messages.

In an automation, choose the action *Change something*, then *Send to the phone*, and write the message.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **ntfy** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Topic: a name that nobody can guess**: Kept on the hub only, and never shown again.
- **Title**: `Kopplo OS` from the start.
- **Access token, only for a protected topic**: Kept on the hub only, and never shown again. Can be left empty.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Texts

- **Send to the phone**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

Home Assistant's *ntfy* integration also sends with priority, pictures and links, and to several topics. Press **Add another** on its card for another topic.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Topic: a name that nobody can guess* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **ntfy** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
