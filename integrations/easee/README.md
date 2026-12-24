# Easee

Status, power and energy from an Easee charger, and the house current from its Equalizer. Uses Easee's cloud service.

**In Home Assistant:** [easee_hass](https://github.com/nordicopen/easee_hass), from the community  
**Compared with:** version 2026.11.0 (`293856d`)  
**Tried on a real device:** charger with Equalizer, in an earlier version of Kopplo OS  
**Category:** Car chargers  
**Reached:** Internet, read now and then

## Prerequisites

1. Use the e-mail or phone number and the password of the Easee app.
2. An Equalizer is found by itself.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Easee** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **E-mail or phone number**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Serial number, if you have more than one charger**: Can be left empty.
- **Read every (seconds)**: How often the values are read. From 30 to 600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Charger status**
- **Charging power** (W)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Allowed current** (A)
- **What limits the charging**
- **Charging current, phase 1 to 3** (A)
- **Power from the grid (minus: sold)** (W)
- **Bought from the grid in total** (kWh). It counts up, for the use of a day or a month.
- **Sold to the grid in total** (kWh). It counts up, for the use of a day or a month.
- **House current, phase 1 to 3** (A)

### Binary sensors

- **Charger online**: on while connected

### Switches

- **Charging allowed**
- **Smart charging**
- **Cable always locked**
- **Charger in use**

### Numbers

- **Highest current**: 0 to 32 A

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Highest current* by a step
- **Afterwards** lower it again when power is bought

### Charge when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** turn on *Charging allowed*
- **Afterwards** turn it off

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Easee EV Charger* uses the same cloud service and has many more settings and diagnostic values. This one has what automations need: whether charging is allowed, the highest current, smart charging, the cable lock, and the current of the house from the Equalizer. Easee chargers can also speak OCPP: then the integration *OCPP charger* works without the cloud.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Easee** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
