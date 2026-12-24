# Mitsubishi Ecodan (MELCloud)

Temperatures and what the heat pump is working on. Set the hot water, the heating and more hot water at once. Uses Mitsubishi's cloud service MELCloud.

**In Home Assistant:** [MELCloud](https://www.home-assistant.io/integrations/melcloud/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** Ecodan air-to-water heat pump  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

1. Use the e-mail and the password of the MELCloud app. Accounts that have been moved to the new *MELCloud Home* app are not covered.
2. MELCloud blocks accounts that ask too often: leave the reading interval as it is.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Mitsubishi Ecodan (MELCloud)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **E-mail**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (minutes)**: How often the values are read. From 5 to 60, 10 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Works on**
- **Outdoor temperature** (°C)
- **Supply line** (°C)
- **Return line** (°C)
- **Hot water** (°C)
- **Room 2** (°C)

### Switches

- **Heat pump on**
- **Heat water now**

### Numbers

- **Hot water, set to**: 40 to 60 °C
- **Supply line, set to**: 25 to 60 °C
- **Room 2, set to**: 10 to 30 °C

### Selects

- **Heats by**: Room temperature, Fixed supply temperature, Weather curve

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Hot water, set to*
- **Afterwards** set it back

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Room 2, set to* a little
- **Afterwards** set it back

## Data updates

The hub asks the service for new values every 10 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same cloud service as Home Assistant's *MELCloud* integration, for air-to-water heat pumps (Ecodan) only: on and off, what the pump works on, hot water temperature and *Heat now*, room and flow temperature, and whether the room, the flow or the curve decides. Air-to-air units and the timers are left out. Changes reach the heat pump within a minute or two.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Mitsubishi Ecodan (MELCloud)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
