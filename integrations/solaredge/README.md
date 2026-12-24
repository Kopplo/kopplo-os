# SolarEdge

Solar power, battery, house and grid from the SolarEdge monitoring site. SolarEdge allows 300 questions a day, so the values are read every tenth minute.

**In Home Assistant:** [SolarEdge](https://www.home-assistant.io/integrations/solaredge/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** Internet, read now and then

## Prerequisites

You need the site ID and an API key, from *Admin, Site access* on the monitoring site. The installer must sometimes switch it on.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **SolarEdge** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Site ID**
- **API key, from Admin, Site access on the monitoring site**: Kept on the hub only, and never shown again.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power** (W)
- **Power to the house** (W)
- **Power from the grid** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.

This integration only reads. Nothing can be changed with it.

## Examples

Start the car charger or the water heater when the sun gives more than the house needs.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Use the surplus

- **When** *Power from the grid* is below -1,500 W for 5 minutes
- **Then** turn on something that needs much power
- **Afterwards** turn it off when power is bought

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same cloud service as Home Assistant's *SolarEdge* integration, which allows 300 questions a day. For values every few seconds, use *SunSpec*, which asks the inverter itself at home.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key, from Admin, Site access on the monitoring site* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **SolarEdge** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
