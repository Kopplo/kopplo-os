# MeteoAlarm

Weather warnings for a region in Europe from the national weather services, collected by MeteoAlarm: what kind, how serious and until when.

**In Home Assistant:** [MeteoAlarm](https://www.home-assistant.io/integrations/meteoalarm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Write the region exactly as it is written at meteoalarm.org. A wrong name looks the same as no warnings, so check it on a day when your region has one.

The list of a large country can be too long for the hub on a stormy day; the values are then empty, and the log says why. For Sweden, Norway, Germany and the USA the integrations **SMHI**, **MET Norway alerts**, **DWD** and **NWS** are lighter.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **MeteoAlarm** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Country**: One of: austria, belgium, bosnia-herzegovina, bulgaria, croatia, cyprus, czechia, denmark, estonia, finland, france, germany, greece, hungary, iceland and more. `sweden` from the start.
- **Region, as MeteoAlarm writes it**
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Warnings**
- **Most serious warning**
- **Severity**
- **Begins**
- **Ends**

### Binary sensors

- **Warning**: on when it is not safe

This integration only reads. Nothing can be changed with it.

## Examples

Roll in the awning when it blows, or leave out the watering when it rains.

## Data updates

The hub asks the service for new values every 600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same warning, without the long description and advice. Home Assistant can choose the language; here it is the one in the list.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **MeteoAlarm** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
