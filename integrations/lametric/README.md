# LaMetric Time

The LaMetric clock: shows a message, and volume, brightness, mode and Bluetooth.

**In Home Assistant:** [LaMetric](https://www.home-assistant.io/integrations/lametric/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, read now and then

## Supported devices

The LaMetric clock.

## Prerequisites

The API key stands in the LaMetric app, in the settings of the clock, or at developer.lametric.com under My Devices.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **LaMetric Time** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the clock**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **API key**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Wi-Fi** (%)

### Switches

- **Brightness by itself**
- **Bluetooth**

### Numbers

- **Volume**: 0 to 100 %
- **Brightness**: 2 to 100 %

### Selects

- **Mode**: auto, kiosk, manual, schedule

### Texts

- **Show a message**

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Messages, volume, brightness and Bluetooth as there. Icons and sounds in messages and changing apps are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **LaMetric Time** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
