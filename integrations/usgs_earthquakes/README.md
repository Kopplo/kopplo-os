# Earthquakes

Earthquakes near your home, from the United States Geological Survey: the newest, its strength, distance, depth and time, and how many in the last week.

**In Home Assistant:** [U.S. Geological Survey Earthquake Hazards (USGS)](https://www.home-assistant.io/integrations/usgs_earthquakes_feed/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Nothing is needed: the service is open and free. Your place is sent to it with every question.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Earthquakes** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Within (km)**: From 10 to 5000, 500 from the start.
- **From this strength**: From 0 to 9, 3 from the start.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Earthquakes in seven days**
- **Newest**
- **Strength**
- **Distance** (km)
- **Depth** (km)
- **Happened**

This integration only reads. Nothing can be changed with it.

## Examples

Prepare the heating for the cold, or air when the air outside is good.

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant puts every earthquake on its map. Here the newest one and the number in a week are shown, for messages and automations.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Earthquakes** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
