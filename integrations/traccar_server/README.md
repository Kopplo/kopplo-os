# Traccar

Trackers in cars, boats, trailers and pets through your own Traccar server: whether they are at home, how far away, speed and battery.

**In Home Assistant:** [Traccar Server](https://www.home-assistant.io/integrations/traccar_server/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Cars and fuel  
**Reached:** At home, read now and then

## Supported devices

Trackers in cars, boats, trailers and pets through your own Traccar server.

## Prerequisites

In Traccar: *Settings, Account*, make a token. Port 8082 is used unless you write another one. The hub keeps the distance, not the position.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Traccar** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Traccar server, with its port**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Token**: Kept on the hub only, and never shown again.
- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Home reaches (m)**: From 50 to 2000, 150 from the start.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Distance from home** (km)
- **Speed** (km/h)
- **Battery** (%)

### Binary sensors

- **At home**: on when at home
- **In contact**: on while connected
- **Moving**: on when something moves

This integration only reads. Nothing can be changed with it.

## Examples

Charge until the car has what it needs, at the cheapest time.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Light when somebody comes

- **When** *Moving* turns on, and the sun is down
- **Then** turn on a light
- **Afterwards** turn it off when nothing has moved for 5 minutes

### Full enough

- **When** *Battery* is above 80 %
- **Then** stop the charger

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Traccar Server* puts the trackers on a map, knows Traccar's own areas and tells events. Here is what an automation needs: at home or not, and how far away.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Traccar** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
