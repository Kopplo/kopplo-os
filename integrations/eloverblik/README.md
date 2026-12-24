# Eloverblik (Denmark)

Your electricity use in Denmark from the grid company: the last whole day, each hour of it, this month and this year.

**In Home Assistant:** [homeassistant-eloverblik](https://github.com/JonasPed/homeassistant-eloverblik), from the community  
**Compared with:** version 0.6.2 (`ac398ed`)  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at eloverblik.dk with MitID.
2. Under *Data sharing*, make a token for yourself. It lasts a year.
3. The metering point is on your bill and in Eloverblik: 18 digits that begin with 57.

The numbers come a day or two late: it is the grid company that sends them. For the power now, use a meter reader.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Eloverblik (Denmark)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Token**: Kept on the hub only, and never shown again.
- **Metering point (18 digits)**

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **The last whole day** (kWh)
- **The last whole day, date**
- **This month** (kWh)
- **This year** (kWh)

This integration only reads. Nothing can be changed with it.

## Examples

Follow the use day by day in the history.

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

*Eloverblik* from the community also shows each hour and the tariffs. For tariffs in the price, see *Energi Data Service*.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Eloverblik (Denmark)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
