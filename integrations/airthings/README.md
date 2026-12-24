# Airthings

Radon, carbon dioxide, temperature, humidity and air quality from Airthings devices that are connected to its cloud through a hub or Wi-Fi.

**In Home Assistant:** [Airthings](https://www.home-assistant.io/integrations/airthings/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** Internet, read now and then

## Prerequisites

1. The devices must reach Airthings' cloud: through a SmartLink hub, a View with Wi-Fi, or a Renew.
2. Make an API client at consumer-api-doc.airthings.com and copy its client ID and secret.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Airthings** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Client ID, made at consumer-api-doc.airthings.com**
- **Client secret**: Kept on the hub only, and never shown again.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Radon** (Bq/m³)
- **Carbon dioxide** (ppm)
- **Temperature** (°C)
- **Battery** (%)

This integration only reads. Nothing can be changed with it.

## Examples

Start the ventilation when the air gets bad, or get a message about it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Fresh air when it is needed

- **When** *Carbon dioxide* is above 1,000 ppm for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 800 ppm

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same cloud service as Home Assistant's *Airthings* integration. Home Assistant can also read some Airthings devices straight over Bluetooth, with *Airthings BLE*. That needs a connection to the device, and this hub only listens to Bluetooth.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Client secret* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Airthings** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
