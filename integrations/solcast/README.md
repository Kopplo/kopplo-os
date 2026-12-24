# Solcast (solar forecast)

How much your solar panels will give today and tomorrow, and the power for each half hour ahead, from Solcast's satellites.

**In Home Assistant:** [ha-solcast-solar](https://github.com/BJReplay/ha-solcast-solar), from the community  
**Compared with:** version 4.7.0 (`26f58cf`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** Internet, read now and then

## Prerequisites

1. Make a free account at solcast.com as a home owner and describe your roof.
2. Copy the *resource ID* of the roof, and the API key under your account.

The free account allows ten questions a day, so the hub asks every three hours.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Solcast (solar forecast)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **API key**: Kept on the hub only, and never shown again.
- **Resource ID of the roof**
- **Resource ID of another roof**: Can be left empty.
- **Show**: One of: Most likely, Careful, Hopeful. `Most likely` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power forecast** (W). It also holds the hours to come.
- **Solar energy left today, forecast** (kWh)
- **Solar energy tomorrow, forecast** (kWh)

This integration only reads. Nothing can be changed with it.

## Examples

Compare the days in the history, and start something when the sun shines.

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

*Solcast PV Forecast* from the community keeps the past as well and can correct the forecast by what the panels gave. *Forecast.Solar* needs no account.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Solcast (solar forecast)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
