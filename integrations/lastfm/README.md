# Last.fm

What you listen to at Last.fm: the song now, the last one, the favourite and how many in all.

**In Home Assistant:** [Last.fm](https://www.home-assistant.io/integrations/lastfm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** Internet, read now and then

## Prerequisites

Make a key at last.fm/api/account/create. The profile must be open for others to see.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Last.fm** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Last.fm name**: The one you sign in with.
- **Last.fm API key**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Song now**
- **Last song**
- **Songs in all**
- **Favourite song**

### Binary sensors

- **Listening**

This integration only reads. Nothing can be changed with it.

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values for one person. For more people, press **Add another**. Hidden profiles are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Last.fm API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Last.fm** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
