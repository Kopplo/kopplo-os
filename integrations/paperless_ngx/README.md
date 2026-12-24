# Paperless-ngx

A Paperless-ngx archive: how many documents there are, how many wait in the inbox, free space, and whether all parts work.

**In Home Assistant:** [Paperless-ngx](https://www.home-assistant.io/integrations/paperless_ngx/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home and internet, read now and then

## Supported devices

A Paperless-ngx archive.

## Prerequisites

Make a token in Paperless under **My Profile**. The state of the parts needs an administrator.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Paperless-ngx** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as http://192.168.1.50:8000**: With `http://` or `https://` in front, and the port if there is one.
- **Token**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Documents**
- **In the inbox**
- **Letters in all**
- **Tags**
- **Correspondents**
- **Kinds of documents**
- **Disk** (GB)
- **Free space** (GB)
- **What is wrong**

### Binary sensors

- **Fault**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something is down.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is wrong

- **When** *Fault* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 300 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values as in Home Assistant. News of updates is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Paperless-ngx** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
