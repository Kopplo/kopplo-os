# Hydrawise (Hunter)

Hunter Hydrawise watering controllers: each zone on and off, the next watering and the rain sensor.

**In Home Assistant:** [Hunter Hydrawise](https://www.home-assistant.io/integrations/hydrawise/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** Internet, read now and then

## Prerequisites

In the Hydrawise app: *More, Account details, Generate API key*. The first controller of the account is used.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Hydrawise (Hunter)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **Water for (minutes) when a zone is turned on**: From 1 to 240, 10 from the start.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Lawn, waters again in** (h)
- **Hedge, waters again in** (h)
- **Pots, waters again in** (h)

### Switches

- **Lawn**
- **Hedge**
- **Pots**

### Buttons

- **Stop all watering**

## Examples

Leave out the watering when rain is on its way, or send the mower home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### No watering in the rain

- **When** the rain expected today is more than 5 mm
- **Then** turn off *Lawn*

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Hydrawise* signs in with the account's password and also shows use of water, how much was watered today and each controller by itself. Here the simpler key is enough.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Hydrawise (Hunter)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
