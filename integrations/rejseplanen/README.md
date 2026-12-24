# Rejseplanen (Denmark)

Next departures from any stop or station in Denmark: train, bus, metro, light rail and ferry, with delays.

**In Home Assistant:** [Rejseplanen](https://www.home-assistant.io/integrations/rejseplanen/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

Ask for a free access ID at labs.rejseplanen.dk. It is for your own use, and the number of questions a month is limited.

Write the name of the stop, and look at the value *Stop* afterwards to see that the right one was found.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Rejseplanen (Denmark)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Access ID**: Kept on the hub only, and never shown again.
- **Stop (name or number)**
- **Only these lines, with commas between**: Can be left empty.
- **Only towards (a part of the name)**: Can be left empty.
- **Minutes to walk to the stop**: From 0 to 60, 0 from the start.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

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

This integration only reads. Nothing can be changed with it.

## Examples

See on the wall when it is time to leave.

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. Home Assistant's *Rejseplanen* reads several stops with one login; here you add the integration's stop, one at a time.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Access ID* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Rejseplanen (Denmark)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
