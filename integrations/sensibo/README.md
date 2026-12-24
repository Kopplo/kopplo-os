# Sensibo

Air conditioners and air heat pumps with Sensibo: room temperature, humidity and what the unit does, and if you want also on, off and temperature.

**In Home Assistant:** [Sensibo](https://www.home-assistant.io/integrations/sensibo/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** Internet, read now and then

## Prerequisites

Make an API key at home.sensibo.com/me/api.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Sensibo** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key, made at home.sensibo.com/me/api**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)
- **Fan**

### Switches

- **On**

### Numbers

- **Set temperature**: 10 to 32 °C

### Selects

- **Mode**: Automatic, Heating, Cooling, Drying, Fan

## Examples

Cool with solar power, and turn it down when nobody is at home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

### Cool with the sun

- **When** *Power from the grid* of your meter is below -1,000 W for 5 minutes, and the room is warm
- **Then** turn on *On*
- **Afterwards** turn it off when power is bought

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same cloud service as Home Assistant's *Sensibo* integration: on and off, mode, temperature, the room's temperature and humidity, how it feels, movement and the quality of the air where the device has it. Timers, Climate React and Pure Boost are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key, made at home.sensibo.com/me/api* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Sensibo** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
