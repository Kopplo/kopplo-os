# tado

tado thermostats, radiator knobs, hot water and air conditioning (V2, V3, V3+ and X): room temperature, humidity, how much it heats, set temperature, schedule, and home or away.

**In Home Assistant:** [Tado](https://www.home-assistant.io/integrations/tado/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

After installing, the integration shows an address and a code. Open the address, sign in to tado and approve. That is done once.

tado allows only about a hundred questions a day without its subscription, so the rooms are read every quarter of an hour. With the subscription (Auto-Assist) you can read more often.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **tado** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **A change lasts**: One of: Until the next time in the schedule, Until you change it. `Until the next time in the schedule` from the start.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 900 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)
- **Heating** (%)

### Binary sensors

- **Open window**: on when open
- **In contact**: on while connected

### Numbers

- **Set temperature**: 5 to 25 °C

### Selects

- **Mode**: Schedule, On, Off
- **Home or away**: Home, Away

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Open window* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Set temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the service for new values every 900 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same rooms and controls as Home Assistant's *tado*, for tado X as well, which Home Assistant leaves to Matter. Not here: phones that are at home, the offset of a thermostat, and tado's own meter readings.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **tado** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
