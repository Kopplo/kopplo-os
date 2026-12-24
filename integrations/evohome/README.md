# Honeywell evohome

Honeywell Home and Resideo evohome, Round and T87RF in Europe: temperature and set temperature of each zone, hot water, and how the system runs.

**In Home Assistant:** [Honeywell Total Connect Comfort (Europe)](https://www.home-assistant.io/integrations/evohome/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

The e-mail and password of Honeywell's *Total Connect Comfort* for Europe (international.mytotalconnectcomfort.com). The service gets tired of many questions, so the hub asks every five minutes.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Honeywell evohome** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **E-mail**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 180 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Hot water** (°C)

### Binary sensors

- **In contact**: on while connected

### Switches

- **Follows the schedule**

### Numbers

- **Set temperature**: 5 to 35 °C

### Selects

- **The system runs**: Heating off, By the schedule, Saving, Away, Day off, Own schedule
- **Hot water runs**: By the schedule, On, Off

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Set temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the service for new values every 300 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service as Home Assistant's *Honeywell Total Connect Comfort (Europe)*. A change here lasts until you follow the schedule again.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Honeywell evohome** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
