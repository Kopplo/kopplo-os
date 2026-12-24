# Atag One

The thermostat Atag One and its boiler: room and water temperatures, pressure, flame, and control of heating and hot water.

**In Home Assistant:** [Atag](https://www.home-assistant.io/integrations/atag/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

The thermostat Atag One and its boiler.

## Prerequisites

The thermostat and the hub must be on the same network. The first time the thermostat asks if the hub may come in: press *Yes* on its screen.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Atag One** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Atag One**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Room temperature** (°C)
- **Outside temperature** (°C)
- **Outside, mean** (°C)
- **Hot water** (°C)
- **Flow temperature** (°C)
- **Return temperature** (°C)
- **Water pressure** (bar)
- **Burning hours** (h)
- **Flame** (%)
- **Controlled by**

### Binary sensors

- **Burner**: on while it runs
- **Heating**: on while it runs
- **Making hot water**: on while it runs

### Numbers

- **Wanted temperature**: 4 to 27 °C
- **Wanted hot water**: 40 to 65 °C

### Selects

- **Mode**: Manual, Automatic, Extend, Fireplace

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Wanted hot water*
- **Afterwards** set it back

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Wanted temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values, heating and hot water. Vacation is shown but is started on the thermostat, since it needs dates.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Atag One** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
