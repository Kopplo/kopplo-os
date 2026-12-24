# GeoSphere Austria warnings

Weather warnings for a place in Austria from GeoSphere Austria: the level and kind now, and what is coming.

**In Home Assistant:** [GeoSphere Austria Warnings](https://www.home-assistant.io/integrations/geosphere_austria_warnings/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Nothing is needed. The hub's place is used from the start; it must be in Austria.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **GeoSphere Austria warnings** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Town**
- **Now: warnings**
- **Now: level**
- **Now: kind**
- **Now: begins**
- **Now: ends**
- **Coming: warnings**
- **Coming: level**
- **Coming: kind**
- **Coming: begins**
- **Coming: ends**

### Binary sensors

- **Warning**: on when it is not safe

This integration only reads. Nothing can be changed with it.

## Examples

Roll in the awning when it blows, or leave out the watering when it rains.

## Data updates

The hub asks the service for new values every 600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values. The full text of each warning is left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **GeoSphere Austria warnings** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
