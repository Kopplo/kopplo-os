# ResRobot (all of Sweden)

Next departures from any stop or station in Sweden: train, bus, tram, metro and boat, for all the regions.

**In Home Assistant:** [integration](https://github.com/hasl-sensor/integration), from the community  
**Compared with:** version 4.0.1 (`6cdfdb9`)  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at trafiklab.se: create a project and add *ResRobot v2.1*. The free level allows 30 000 questions a month, which is one every 90 seconds.

Write the name of the stop, and look at the value *Stop* afterwards to see that the right one was found.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **ResRobot (all of Sweden)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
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

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. The community integration *HASL* uses the same service for whole journeys.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **ResRobot (all of Sweden)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
