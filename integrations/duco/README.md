# Duco

Duco ventilation boxes with a Connectivity board: how it runs, flow, temperatures, and the humidity and CO2 of each sensor and valve.

**In Home Assistant:** [Duco](https://www.home-assistant.io/integrations/duco/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Duco ventilation boxes with a Connectivity board.

## Prerequisites

The box needs Duco's *Connectivity Board 2.0* and must be on the home network. No password is needed. The board counts how often it is written to and refuses after a few hundred times a day, so let automations change it only when needed.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Duco** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Duco box**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)
- **Air quality by humidity** (%)
- **Flow** (%)
- **Time left** (min)
- **Carbon dioxide** (ppm)
- **Air quality by CO2** (%)
- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **Days left for the filter** (d)

### Selects

- **Runs**: Automatic, Away, Low, Medium, High, Low for a while, Medium for a while, High for a while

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

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local service as Home Assistant's *Duco*.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Duco** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
