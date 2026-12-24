# Renson Endura Delta

Renson Endura Delta ventilation: level, airflow, air quality, temperatures, filter, and level by hand, breeze and timer.

**In Home Assistant:** [Renson](https://www.home-assistant.io/integrations/renson/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Renson Endura Delta ventilation.

## Prerequisites

The unit must be on the home network with its own cable or Wi-Fi.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Renson Endura Delta** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the ventilation unit**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Ventilation now**
- **Carbon dioxide** (ppm)
- **Air quality, less is better** (ppm)
- **Humidity of the extract air** (%)
- **Extract air** (°C)
- **Outside air** (°C)
- **Airflow out** (m³/h)
- **Airflow in** (m³/h)
- **Filter lasts** (d)

### Binary sensors

- **Frost protection**

### Switches

- **Breeze on warm nights**

### Numbers

- **Bypass above**: 0 to 50 °C

### Selects

- **Level by hand**: Automatic, Level 1, Level 2, Level 3, Level 4, Holiday

### Buttons

- **Level 4 for 30 minutes**

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Fresh air when it is needed

- **When** *Carbon dioxide* is above 1,000 ppm for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 800 ppm

### Dry the bathroom

- **When** *Humidity of the extract air* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The most used values, the level by hand, breeze, bypass and a timer. Day and night times, limits of the air quality and firmware updates are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Renson Endura Delta** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
