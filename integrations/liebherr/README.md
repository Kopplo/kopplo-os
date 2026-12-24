# Liebherr SmartDevice

Liebherr fridges, freezers and wine coolers: temperatures of each zone, SuperCool, SuperFrost, party and night mode, ice maker.

**In Home Assistant:** [Liebherr](https://www.home-assistant.io/integrations/liebherr/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** Internet, read now and then

## Prerequisites

The appliance needs a SmartDeviceBox and must be in the SmartDevice app. In the app: *Settings, Beta features*, switch on the HomeAPI and copy the key.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Liebherr SmartDevice** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 120 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature, top** (°C)

### Switches

- **SuperFrost, bottom**

### Numbers

- **Set temperature, top**: 2 to 8 °C
- **Presentation light**: 0 to 5

### Selects

- **Ice maker, bottom**: Off, On, Max ice

## Examples

Get a message when the machine is ready.

## Data updates

The hub asks the service for new values every 120 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service as Home Assistant's *Liebherr*, with the same controls. Opening the door by itself (AutoDoor) is left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Liebherr SmartDevice** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
