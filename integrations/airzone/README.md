# Airzone

Airzone zoned heating and cooling on the home network: temperature, humidity and set temperature of each zone, on and off, and heating, cooling or fan for the system.

**In Home Assistant:** [Airzone](https://www.home-assistant.io/integrations/airzone/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Airzone zoned heating and cooling on the home network.

## Prerequisites

Give the Airzone webserver a fixed address in the router. The local service answers at port 3000 and needs no password; older webservers may need an update from Airzone.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Airzone** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Airzone webserver**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)

### Binary sensors

- **Asks for air or heat**: on while it runs
- **Problem**: on when something is wrong

### Switches

- **On**

### Numbers

- **Set temperature**: 15 to 30 °C

### Selects

- **Mode of the system**: Off, Fan, Cool, Heat, Dry

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

### Less air while you are away

- **When** the workday sensor is on and it is 08:00
- **Then** lower *On*
- **Afterwards** raise it at 16:00

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local service as Home Assistant's *Airzone*. Hot water, air quality and the grilles are not here.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Airzone** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
