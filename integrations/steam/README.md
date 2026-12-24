# Steam

Who is online on Steam and what they play.

**In Home Assistant:** [Steam](https://www.home-assistant.io/integrations/steam_online/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** Internet, read now and then

## Prerequisites

Get a key at steamcommunity.com/dev/apikey. The number of 17 digits stands in the account details on Steam. Others are only shown when their profile is public.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Steam** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Web API key**: Kept on the hub only, and never shown again.
- **SteamID64 numbers, with commas between**
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Plays**

This integration only reads. Nothing can be changed with it.

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

State and game. The level, pictures and how long somebody has played are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Web API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Steam** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
