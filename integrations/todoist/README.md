# Todoist

Your tasks in Todoist: how many for today and how many too late, the next one, and a way to add a task from an automation.

**In Home Assistant:** [Todoist](https://www.home-assistant.io/integrations/todoist/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Calendars and lists  
**Reached:** Internet, read now and then

## Prerequisites

In Todoist: *Settings, Integrations, Developer*, copy the API token.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Todoist** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API token**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **For today**
- **Too late**
- **The tasks**

### Texts

- **Add a task**

## Examples

Get a message the evening before.

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Todoist* shows each project as a list you can tick off. Here you get the numbers, and an automation can add a task, with the day in the text as in Todoist itself: *Change the filter tomorrow*.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Todoist** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
