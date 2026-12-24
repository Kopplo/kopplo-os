# Renault and Dacia

Renault and Dacia cars with My Renault or My Dacia, in Europe: battery, range, charging, mileage, fuel and temperature; start charging and preheat.

**In Home Assistant:** [Renault](https://www.home-assistant.io/integrations/renault/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Cars and fuel  
**Reached:** Internet, read now and then

## Prerequisites

Use the e-mail and password of the app My Renault or My Dacia. An account that asks for a code at every login does not work. Renault allows few questions; every ten minutes is a good pace.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Renault and Dacia** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **E-mail**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Country**
- **Preheat to (°C)**: From 16 to 26, 21 from the start.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Range** (km)
- **Energy in the battery** (kWh)
- **Temperature of the battery** (°C)
- **Plug**
- **Charging**
- **Time until full** (min)
- **Driven in total** (km)
- **Temperature outside** (°C)

### Buttons

- **Start charging**
- **Preheat**

## Examples

Charge until the car has what it needs, at the cheapest time.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Full enough

- **When** *Battery* is above 80 %
- **Then** stop the charger

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 600 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Renault* also shows the position, tyre pressure and the plan for charging, can choose between charging at once and by plan, and works outside Europe. What the car's model does not tell is left out by itself.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Renault and Dacia** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
