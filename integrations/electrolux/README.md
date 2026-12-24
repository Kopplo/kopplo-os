# Electrolux, AEG and Frigidaire

Connected appliances from Electrolux, AEG and Frigidaire: washing machines, dryers, dishwashers, fridges, air conditioners and purifiers. What they are doing, and settings you can change.

**In Home Assistant:** [Electrolux](https://www.home-assistant.io/integrations/electrolux/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at developer.electrolux.one with the account of your Electrolux or AEG app.
2. Make an API key there.
3. Press *Generate token* and copy the **refresh token**. The hub renews it by itself after that.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Electrolux, AEG and Frigidaire** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **Refresh token**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 120 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Temperature** (°C)
- **Filter**
- **Alerts**
- **Phase**
- **Door**
- **Remote control**
- **Time left** (min)
- **Worked in total** (h)
- **Number of programs**
- **Water hardness**
- **PM2.5** (µg/m³)
- **State, fridge**
- **Door, fridge**
- **State, freezer**
- **Door, freezer**

### Binary sensors

- **In contact**: on while connected
- **Clean air**

### Switches

- **Sleep mode**
- **On**
- **Child lock**
- **Lights on it**
- **Holiday mode**
- **Energy saving**
- **Fast cooling, fridge**
- **Fast cooling, freezer**

### Numbers

- **Set temperature**: 15.56 to 32.22 °C
- **Fan speed**: 1 to 3
- **Set temperature, fridge**: 1 to 8 °C
- **Set temperature, freezer**: -24 to -16 °C

### Selects

- **Mode**: Cool, Eco, Fanonly, Off
- **Fan**: Auto, High, Low, Middle
- **Sound when done**: No sound, Short sound

## Examples

Get a message when the machine is ready.

## Data updates

The hub asks the service for new values every 120 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Built on the brand's own open service, as Home Assistant's *Electrolux*. That one gets changes at once, can start programs and has robot vacuums with maps. Here the hub asks every two minutes. Ovens and hobs are only read, for safety.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* and *Refresh token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Electrolux, AEG and Frigidaire** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
