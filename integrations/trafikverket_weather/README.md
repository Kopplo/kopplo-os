# Trafikverket weather stations

Measured weather by the road from one of Trafikverket's 800 stations: air and road temperature, wind, rain and snow, ice and water on the road.

**In Home Assistant:** [Trafikverket Weather Station](https://www.home-assistant.io/integrations/trafikverket_weatherstation/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at data.trafikverket.se. Find the name of the station near you on the map at trafikverket.se (*Trafikinformation, Väglag och väder*).

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Trafikverket weather stations** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **Name of the station**
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)
- **Dew point** (°C)
- **Visibility** (m)
- **Wind** (m/s)
- **Wind direction** (°)
- **Gusts, last half hour** (m/s)
- **Falling now**
- **Rain and snow, last half hour** (mm)
- **Temperature of the road** (°C)

### Binary sensors

- **Ice on the road**
- **Snow on the road**
- **Water on the road**

This integration only reads. Nothing can be changed with it.

## Examples

Roll in the awning when it blows, or leave out the watering when it rains.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Roll in the awning

- **When** *Wind* is above 10 m/s
- **Then** close the awning

### Watch out for frost

- **When** *Temperature* is below 2 °C
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values as Home Assistant's *Trafikverket Weather Station*. Some stations lack some of them.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Trafikverket weather stations** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
