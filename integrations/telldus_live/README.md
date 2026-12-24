# Telldus Live

Tellstick ZNet and Net through Telldus Live: switches, dimmers and sensors for temperature, humidity and power.

**In Home Assistant:** [Telldus Live](https://www.home-assistant.io/integrations/tellduslive/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** Internet, read now and then

## Prerequisites

Open https://pa-api.telldus.com, log in with your Telldus account and choose *Generate a private token for my user only*. Copy the four keys here.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Telldus Live** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Public key**: Kept on the hub only, and never shown again.
- **Private key**: Kept on the hub only, and never shown again.
- **Token**: Kept on the hub only, and never shown again.
- **Token secret**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 120 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)

### Switches

- **On**

### Numbers

- **Brightness**: 0 to 100 %

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the service for new values every 120 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service as Home Assistant's *Telldus Live* integration. The local API of the ZNet and blinds are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Public key* and *Private key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Telldus Live** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
