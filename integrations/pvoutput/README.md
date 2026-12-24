# PVOutput

The power and energy of a solar system that is registered at PVOutput.org, yours or somebody else's.

**In Home Assistant:** [PVOutput](https://www.home-assistant.io/integrations/pvoutput/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** Internet, read now and then

## Prerequisites

At pvoutput.org: *Settings*, switch on the API access and copy the key; the system ID is on the same page. An address allows sixty questions an hour.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **PVOutput** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **System ID**
- **Read every (seconds)**: How often the values are read. From 120 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power** (W)
- **Solar energy today** (kWh)
- **Power used** (W)
- **Energy used today** (kWh). It counts up, for the use of a day or a month.
- **Temperature** (°C)
- **Voltage** (V)
- **Last report**

This integration only reads. Nothing can be changed with it.

## Examples

Compare the days in the history, and start something when the sun shines.

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as Home Assistant's *PVOutput*. Sending your own output there is not made yet.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **PVOutput** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
