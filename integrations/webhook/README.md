# Webhook

An address on the hub that your own devices and scripts call. What they send, as JSON or behind the question mark, becomes values that automations can use. Shelly's actions, phones and small boards can do this.

**In Home Assistant:** [Webhook](https://www.home-assistant.io/integrations/webhook/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, changes come at once

## Prerequisites

1. Add the integration, then copy its address into the device or script that shall call it.
2. The address is a secret: who has it can send values.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Webhook** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Without a call for this many minutes a value is unavailable (0: it stays)**: From 0 to 100000, 0 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Air humidity**
- **Calls**
- **Note**
- **Battery** (%)

### Binary sensors

- **Door**

This integration only reads. Nothing can be changed with it.

## Examples

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub keeps a connection open, and the device tells about changes at once. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Webhook* trigger starts an automation. Here a call becomes values, such as `{"temperature": 21.5}` or `?door=1`, which automations and the history then use like any other value.

## Troubleshooting

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Webhook** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
