# DWD weather warnings

Weather warnings of the German weather service DWD for a town or district: level, what kind, and until when, for now and for what is coming.

**In Home Assistant:** [Deutscher Wetterdienst (DWD) Weather Warnings](https://www.home-assistant.io/integrations/dwd_weather_warnings/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Look up your warning cell in the list *Warncell-IDs* of the DWD. A town's number begins with 8, a district's with 1, a lake's with 2 and the coast's with 5.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **DWD weather warnings** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Warning cell, such as 809162000**
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Now: level**
- **Now: kind**
- **Now: event**
- **Now: headline**
- **Now: begins**
- **Now: ends**
- **Coming: level**
- **Coming: kind**
- **Coming: event**
- **Coming: headline**
- **Coming: begins**

### Binary sensors

- **Now: warning**: on when it is not safe
- **Coming: warning**: on when it is not safe

This integration only reads. Nothing can be changed with it.

## Examples

Roll in the awning when it blows, or leave out the watering when it rains.

## Data updates

The hub asks the service for new values every 600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values for one cell. Finding the cell from your place or its name, and the long texts, are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **DWD weather warnings** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
