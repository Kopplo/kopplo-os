# Forecast.Solar

What your solar panels will give, hour by hour today and tomorrow, for charging the car or battery at the right time.

**In Home Assistant:** [Forecast.Solar](https://www.home-assistant.io/integrations/forecast_solar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** Internet, read now and then

## Prerequisites

Free for private use, without an account. The free service answers at most 12 questions an hour from your home, so do not add it many times.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Forecast.Solar** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.
- **Tilt of the panels (degrees, 0 is flat)**: From 0 to 90, 35 from the start.
- **Direction (degrees: -90 east, 0 south, 90 west)**: From -180 to 180, 0 from the start.
- **Size of the system (kWp)**: From 0.1 to 100.
- **Direction of a second roof, if any**: From -180 to 180.
- **Size on the second roof (kWp)**: From 0.1 to 100.
- **API key, only with a subscription**: Kept on the hub only, and never shown again. Can be left empty.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power now, forecast** (W)
- **Solar power forecast** (W). It also holds the hours to come.
- **Solar energy today, forecast** (kWh)
- **Solar energy tomorrow, forecast** (kWh)

This integration only reads. Nothing can be changed with it.

## Examples

Compare the days in the history, and start something when the sun shines.

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service and values as Home Assistant's *Forecast.Solar* integration. Two roofs can be added together. Damping and the size of the inverter are left out.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Forecast.Solar** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
