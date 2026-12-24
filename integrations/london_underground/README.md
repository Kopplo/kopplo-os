# London Underground

The state of the lines in London: Underground, Overground, Elizabeth line and DLR. Good service, or what is wrong.

**In Home Assistant:** [London Underground](https://www.home-assistant.io/integrations/london_underground/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to sign up for. Write the lines you use.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **London Underground** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Lines, with commas between**: `victoria, jubilee` from the start.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Victoria**
- **Victoria, what is wrong**
- **Hammersmith & City**
- **Hammersmith & City, what is wrong**

### Binary sensors

- **Trouble on a line**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Examples

See on the wall when it is time to leave.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is wrong

- **When** *Trouble on a line* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as Home Assistant's *London Underground*, with one value more that says if any of your lines has trouble.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **London Underground** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
