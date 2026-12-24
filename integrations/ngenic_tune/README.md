# Ngenic Tune

Ngenic Tune controls the heat pump from the indoor temperature: rooms, wanted temperature, humidity and outdoor temperature.

**In Home Assistant:** [ngenic-hass-platform](https://github.com/sfalkman/ngenic-hass-platform), from the community  
**Compared with:** the version of December 2026 (`ce9431b`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

Make an API token at https://developer.ngenic.se with your Ngenic login and copy it here.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Ngenic Tune** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API token**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 120 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)
- **Outdoor** (°C)
- **Outdoor temperature the heat pump is told** (°C)

### Numbers

- **Wanted temperature**: 10 to 28 °C

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Wanted temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *Ngenic* asks the same service. Ngenic's electricity meter Track and the holiday setting are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Ngenic Tune** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
