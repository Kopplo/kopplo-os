# SFR Box

The router SFR Box in France: line, speeds, faults, temperature, voltage and restart.

**In Home Assistant:** [SFR Box](https://www.home-assistant.io/integrations/sfr_box/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

The router SFR Box in France.

## Prerequisites

Nothing needs to be switched on in the box.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **SFR Box** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the box**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address. `192.168.1.1` from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Voltage of the supply** (V)
- **Running for** (d)
- **Kind of line**
- **Line down** (Mbit/s)
- **Line up** (Mbit/s)
- **Noise margin down** (dB)
- **Noise margin up** (dB)
- **Faults on the line**

### Binary sensors

- **Internet**: on while connected
- **Fibre**: on while connected

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something is down.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is down

- **When** *Internet* has been off for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Too warm

- **When** *Temperature* is above 70 °C for 5 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values. Restarting the box needs a login there and is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **SFR Box** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
