# Helty Flow

Helty Flow ventilation units: fan, temperatures, humidity, carbon dioxide, filter and lamps.

**In Home Assistant:** [Helty Flow](https://www.home-assistant.io/integrations/helty/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Helty Flow ventilation units.

## Prerequisites

For units with Wi-Fi, set up with the Helty app.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Helty Flow** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the unit**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Inside** (°C)
- **Outside** (°C)
- **Humidity** (%)
- **Carbon dioxide** (ppm)
- **Filter used** (h)

### Switches

- **Lamps on the panel**

### Numbers

- **Light**: 0 to 100 %

### Selects

- **Fan**: Off, Low, Medium, High, Highest, Boost, Night, Free cooling

### Buttons

- **The filter is changed**

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Fresh air when it is needed

- **When** *Carbon dioxide* is above 1,000 ppm for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 800 ppm

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values and controls. The timer of the light is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Helty Flow** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
