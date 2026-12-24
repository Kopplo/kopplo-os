# GitHub

A project on GitHub: newest version, stars, open issues and pull requests, forks and the newest change.

**In Home Assistant:** [GitHub](https://www.home-assistant.io/integrations/github/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** Internet, read now and then

## Prerequisites

Public projects need no token, but then GitHub answers only 60 questions an hour for the whole home. Reading uses four each time.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **GitHub** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Project, such as home-assistant/core**
- **Token, if the project is private**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 900 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Newest version**
- **Newest change**
- **Stars**
- **Open pull requests**
- **Open issues**
- **Forks**
- **Watchers**

This integration only reads. Nothing can be changed with it.

## Data updates

The hub asks the service for new values every 900 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The most used values. Discussions and events are left out. There you sign in; here a token is typed when one is needed.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **GitHub** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
