# Venstar

Venstar ColorTouch and Explorer thermostats at home: temperature, humidity, set temperatures for heating and cooling, mode, fan, away and schedule.

**In Home Assistant:** [Venstar](https://www.home-assistant.io/integrations/venstar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

Venstar ColorTouch and Explorer thermostats at home.

## Prerequisites

In the thermostat's menu, switch on **Wi-Fi, Local API**. Give the thermostat a fixed address in the router. A login set for the local interface is not supported yet, since the thermostat then wants an encrypted connection of its own; leave it off.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Venstar** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the thermostat**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name, if one is set**: The one you sign in with. Can be left empty.
- **Password, if one is set**: Kept on the hub only, and never shown again. Can be left empty.
- **PIN of the screen, if it is locked**: Can be left empty.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Humidity** (%)
- **State**
- **Temperature outside** (°C)

### Binary sensors

- **Fan running**: on while it runs
- **Change the air filter**: on when something is wrong

### Switches

- **Fan always on**
- **Away**
- **Schedule**

### Numbers

- **Heat to**: 1.7 to 37.2 °C
- **Cool to**: 1.7 to 37.2 °C

### Selects

- **Mode**: Off, Heat, Cool, Automatic

## Examples

Cool with solar power, and turn it down when nobody is at home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

### Told when something is wrong

- **When** *Change the air filter* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as in Home Assistant for homes: temperatures, humidity, mode, fan, away, schedule, the outdoor sensor and the reminder for the filter. Hours of running per stage and the limits for drying and moistening are left out. Temperatures are shown in °C also when the thermostat uses °F.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Venstar** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
