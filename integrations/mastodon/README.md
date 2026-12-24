# Mastodon

Followers and posts of your Mastodon account, and a post when something happens at home.

**In Home Assistant:** [Mastodon](https://www.home-assistant.io/integrations/mastodon/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Messages  
**Reached:** At home and internet, only sends

## Prerequisites

In Mastodon, open Settings, Development and make an application with the rights *read:accounts* and *write:statuses*. Copy its access token.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Mastodon** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as https://mastodon.social**: With `http://` or `https://` in front, and the port if there is one.
- **Access token**: Kept on the hub only, and never shown again.
- **Who may see posts**: One of: Only you, Followers, Everyone. `Only you` from the start.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 1800 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Followers**
- **Following**
- **Posts**

### Texts

- **Write a post**

## Data updates

Nothing is read. A message is sent when an automation asks for it.

## Differences from Home Assistant

The same values and posts. Pictures, warnings before a post and languages are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Access token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Mastodon** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
