# Tesla through Tessie

Tesla cars through the service Tessie: battery, range, charging, climate, tyres and lock; start and stop charging, its limit and current, and climate.

**In Home Assistant:** [Tessie](https://www.home-assistant.io/integrations/tessie/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Cars and fuel  
**Reached:** Internet, read now and then

## Prerequisites

You need a subscription at tessie.com with your car connected. Make an access token at dash.tessie.com under *Settings, API*. Reading does not wake the car.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tesla through Tessie** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Access token**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Range** (km)
- **Charging**
- **Charging power** (kW)
- **Energy this time** (kWh)
- **Charging current** (A)
- **Voltage** (V)
- **Time until full** (min)
- **Temperature inside** (°C)
- **Temperature outside** (°C)
- **Driven in total** (km)
- **Tyre, front left** (bar)
- **Tyre, front right** (bar)
- **Tyre, rear left** (bar)
- **Tyre, rear right** (bar)

### Binary sensors

- **Awake**: on while connected
- **Locked**
- **Sentry mode**

### Switches

- **Charge**
- **Climate**

### Numbers

- **Charge to**: 50 to 100 %
- **Highest current**: 5 to 32 A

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

The hub asks the service for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Tessie* has about a hundred values and buttons more, such as seats, windows, boot, navigation and the Powerwall. Locking and unlocking the car is left out on purpose.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Access token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tesla through Tessie** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
