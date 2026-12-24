# LG ThinQ

LG washing machines, dryers, dishwashers, fridges, air conditioners, purifiers and dehumidifiers: what they are doing, and what can be changed from afar.

**In Home Assistant:** [LG ThinQ](https://www.home-assistant.io/integrations/lg_thinq/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** Internet, read now and then

## Prerequisites

Sign in at connect-pat.lgthinq.com with your LG account and make a personal access token. Tick the boxes for viewing the devices, their state, and controlling them.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **LG ThinQ** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Personal access token**: Kept on the hub only, and never shown again.
- **Country**
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Number of washes**
- **State**
- **Time left** (min)
- **Used time**
- **Filter lifetime**
- **Temperature** (°C)
- **Humidity** (%)
- **Total pollution**
- **PM1** (µg/m³)
- **PM10** (µg/m³)
- **PM2.5** (µg/m³)

### Binary sensors

- **In contact**: on while connected
- **Remote control allowed**

### Switches

- **Rotate left right**
- **Rotate up down**
- **Power save enabled**
- **On**

### Numbers

- **Set temperature**: 18 to 30 °C
- **Set humidity**: 30 to 70 %

### Selects

- **Mode**: Air clean, Cool, Air dry
- **Fan**: Low, Mid, High, Auto
- **Monitoring enabled**: On working, Always

## Examples

Get a message when the machine is ready.

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Built on LG's own open service, as Home Assistant's *LG ThinQ*. Each appliance tells LG what it can do, and that is what you see here. Home Assistant gets changes at once and shows energy use; here the hub asks every minute. Ovens, hobs and timers are only read, for safety.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Personal access token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **LG ThinQ** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
