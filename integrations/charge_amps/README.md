# Charge Amps

Halo, Aura, Dawn and Luna chargers through Charge Amps' cloud service: status, power, energy, on or off and highest current.

**In Home Assistant:** [hass-chargeamps](https://github.com/kirei/hass-chargeamps), from the community  
**Compared with:** version 2.5.0 (`6c549cf`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** Internet, read now and then

## Prerequisites

You need an account in the Charge Amps app and an API key, which Charge Amps' support gives to owners who ask for one. The chargers that speak OCPP can use the integration *OCPP charger* instead, without the cloud.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Charge Amps** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **E-mail**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **API key from Charge Amps**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Energy this time** (kWh)
- **Charging power** (W)

### Switches

- **Lock the cable**

### Numbers

- **Highest current**: 6 to 32 A

### Selects

- **Mode**: On, Off, Schedule

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Highest current* by a step
- **Afterwards** lower it again when power is bought

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Charge Amps* uses the same service. Starting with a tag, restarting and the lamps of the charger are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password* and *API key from Charge Amps* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Charge Amps** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
