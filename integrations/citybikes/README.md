# CityBikes

City bikes to borrow near your home: free bikes and empty places at the nearest stations.

**In Home Assistant:** [CityBikes](https://www.home-assistant.io/integrations/citybikes/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

Nothing is needed. The networks are listed at citybik.es. Networks with very many stations, such as Paris, can be too large for the hub.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **CityBikes** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Network, or leave empty for the nearest**: Can be left empty.
- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **How many stations**: From 1 to 15, 5 from the start.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Bikes**
- **Empty places**
- **Away** (m)
- **Bikes at these stations**

This integration only reads. Nothing can be changed with it.

## Examples

See on the wall when it is time to leave.

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant takes all stations within a radius or in a list. Here the nearest ones are shown, so a station can change place when a new one opens.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **CityBikes** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
