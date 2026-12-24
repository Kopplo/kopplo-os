# Ecowitt

Weather stations with an Ecowitt gateway or display (GW1100, GW2000, GW3000, HP2560 and others), also Froggit and Waldbeck: weather, soil moisture, rain, lightning and extra sensors.

**In Home Assistant:** [Ecowitt](https://www.home-assistant.io/integrations/ecowitt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** At home, read now and then

## Supported devices

Weather stations with an Ecowitt gateway or display (GW1100, GW2000, GW3000, HP2560 and others), also Froggit and Waldbeck.

## Prerequisites

Give the gateway a fixed address in the router. Nothing has to be set on it, and its own app goes on working. Units do not matter: the hub changes them to metric.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Ecowitt** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the gateway**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 16 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)
- **Feels like** (°C)
- **Dew point** (°C)
- **Wind** (m/s)
- **Gusts** (m/s)
- **Sunshine** (W/m²)
- **UV index**
- **Wind direction** (°)
- **Rain now** (mm/h)
- **Rain today** (mm)
- **Temperature inside** (°C)
- **Humidity inside** (%)
- **Air pressure** (hPa)
- **Lightning today**
- **Distance of the last lightning** (km)
- **Soil moisture** (%)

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

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Ecowitt* waits for the gateway to call and needs an address and a path written on the gateway. This one asks the gateway itself, which newer models can answer. Older consoles without their own page can use the integration *Webhook*. Batteries of the sensors are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Ecowitt** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
