# NS (Dutch railways)

The next trains between two stations in the Netherlands: departure, delay, track, changes, arrival and cancelled or not.

**In Home Assistant:** [Nederlandse Spoorwegen (NS)](https://www.home-assistant.io/integrations/nederlandse_spoorwegen/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

Make a free account at apiportal.ns.nl and subscribe to *Ns-App*; copy the primary key. The code of each station, such as ASD for Amsterdam Centraal, is in the station list of ns.nl and Wikipedia.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **NS (Dutch railways)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **From station (code)**
- **To station (code)**
- **Minutes to get to the station**: From 0 to 180, 0 from the start.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 120 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Stop**
- **Next, leaves in** (min)
- **Next, leaves at**
- **Next, line**
- **Next, towards**
- **Next, platform**
- **Next, delay** (min)
- **Departure 2 to 4**
- **Next, changes**
- **Next, arrives**

### Binary sensors

- **The next train is cancelled**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Examples

See on the wall when it is time to leave.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is wrong

- **When** *The next train is cancelled* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 120 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. Home Assistant's *Nederlandse Spoorwegen* can also look at one fixed time and via a third station.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **NS (Dutch railways)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
