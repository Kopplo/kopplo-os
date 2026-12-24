# Victron EV Charging Station

Victron's EV Charging Station over Modbus: status, power, mode and current.

**In Home Assistant:** [hass-victron](https://github.com/sfstar/hass-victron), from the community  
**Compared with:** the version of December 2026 (`32fb345`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Victron's EV Charging Station over Modbus.

## Prerequisites

In the charger's own page, turn on Modbus TCP and write the hub's address in the list of allowed addresses.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Victron EV Charging Station** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the charger**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power, phase 1 to 3** (W)
- **Charging power** (W)
- **Status**

### Switches

- **Charge**

### Numbers

- **Charging current**: 6 to 32 A

### Selects

- **Mode**: Manual, Automatic, Scheduled

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Charging current* by a step
- **Afterwards** lower it again when power is bought

### Charge when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** turn on *Charge*
- **Afterwards** turn it off

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant reaches this charger through *Victron GX* when it is connected to a GX device; this one asks the charger itself. With a GX device in the house the integration *Victron* is the better one. The current can be set in the mode *Manual*.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Victron EV Charging Station** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
