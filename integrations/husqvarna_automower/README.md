# Husqvarna Automower

Husqvarna Automower with Connect: what the mower does, battery, faults, next start and statistics; start, pause, park and cutting height.

**In Home Assistant:** [Husqvarna Automower](https://www.home-assistant.io/integrations/husqvarna_automower/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at developer.husqvarnagroup.cloud with the same account as in the app.
2. Press *Create application*, write any name, and `http://localhost` as redirect address.
3. Under *Connect new API*, connect *Authentication API* and *Automower Connect API*.
4. Copy the *Application key* and the *Application secret*.

The mower needs Automower Connect. Husqvarna allows 10,000 questions a month; every ten minutes takes 4,500.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Husqvarna Automower** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Application key**
- **Application secret**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **What it does**
- **State**
- **Battery** (%)
- **Number of the fault**
- **Mowed in total** (h)
- **Driven in total** (km)
- **Use of the blades** (h)
- **Bumps**
- **Charges**
- **Next start**

### Binary sensors

- **In contact**: on while connected
- **Fault**: on when something is wrong

### Numbers

- **Cutting height**: 1 to 9

### Buttons

- **Follow the schedule**
- **Mow for three hours**
- **Pause**
- **Park until the next time**
- **Park until told otherwise**

## Examples

Leave out the watering when rain is on its way, or send the mower home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Told when something is wrong

- **When** *Fault* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 600 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Husqvarna Automower* is told of changes at once, over a lasting connection, and also has the calendar, the position on the map, work areas, zones to stay out of and the headlight. The names of all faults are left out: here is their number, which the app explains.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Application secret* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Husqvarna Automower** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
