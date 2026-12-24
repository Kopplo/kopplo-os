# RDW (Dutch vehicles)

Facts about a car with a Dutch number plate: when the APK inspection is due, insurance and recalls.

**In Home Assistant:** [RDW](https://www.home-assistant.io/integrations/rdw/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Cars and fuel  
**Reached:** Internet, read now and then

## Prerequisites

Only the number plate is needed.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **RDW (Dutch vehicles)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Number plate**

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Car**
- **APK valid until**
- **Days until the APK is due** (d)

### Binary sensors

- **Insured**
- **Open recall**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when the price is right, or when something is due.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is wrong

- **When** *Open recall* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as Home Assistant's *RDW*, with the number of days left as well.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **RDW (Dutch vehicles)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
