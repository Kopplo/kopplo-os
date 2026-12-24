# Watergate Sonic

Watergate Sonic water shut-off: flow, pressure, temperature and use of water, and closing and opening the water.

**In Home Assistant:** [Watergate](https://www.home-assistant.io/integrations/watergate/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Water  
**Reached:** At home, read now and then

## Supported devices

Watergate Sonic water shut-off.

## Prerequisites

In the Watergate app, turn on the *local API* for the Sonic. Its address is shown there.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Watergate Sonic** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Sonic**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Valve**
- **Water in total** (m³)
- **Flow** (L/min)
- **Pressure** (bar)
- **Water temperature** (°C)

### Binary sensors

- **Water runs**: on while it runs

### Switches

- **Water on**

## Examples

Get a message when water runs that should not.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Water that never stops

- **When** *Flow* has been above 0 for an hour
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Watergate* is also told by the Sonic when something happens, and has the automatic shut-off with its limits, the buzzer and the battery. The automatic shut-off goes on working by itself; set it in the app.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Watergate Sonic** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
