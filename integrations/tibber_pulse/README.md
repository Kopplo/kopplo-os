# Tibber Pulse at home

The Tibber Pulse on the electricity meter, read directly from its bridge on the home network: power now, energy bought and sold, current and voltage.

**In Home Assistant:** [ha-tibber-pulse-local](https://github.com/marq24/ha-tibber-pulse-local), from the community  
**Compared with:** version 2026.12.8 (`b933a7f`)  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

The Tibber Pulse on the electricity meter, read directly from its bridge on the home network.

## Prerequisites

The bridge's own page must be open. This is done once:

1. Take the bridge out of the socket and put it in again twice within a few seconds until it shines green; it is then its own Wi-Fi network called *Tibber Bridge*.
2. Join that network. The password is the nine characters on the bridge, with the line between.
3. Open http://10.133.70.1, go to *params*, and set *webserver_force_enable* to true.
4. Put the bridge in the socket again.

The password here is the same nine characters. The number of the Pulse is 1 unless you have several.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tibber Pulse at home** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Tibber bridge**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password on the bridge**: Kept on the hub only, and never shown again.
- **Number of the Pulse**: From 1 to 10, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 3 to 3600, 10 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Energy from the grid** (kWh)
- **Energy to the grid** (kWh)
- **Power from the grid** (W)
- **Power to the grid** (W)
- **Voltage L1** (V)
- **Current L1** (A)
- **Power, plus is buying** (W)

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Look after the main fuse

- **When** *Current L1* is above 16 A for 30 seconds
- **Then** lower the car charger or turn off the water heater
- **Afterwards** turn it on again when there is room

### Notice what uses much

- **When** *Power from the grid* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 10 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same way as *Tibber Pulse Local* from the community, for meters that send text (Sweden, Norway, the Netherlands) and SML (Germany). Tibber's own integration needs no opening of the bridge, but goes over the internet.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password on the bridge* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tibber Pulse at home** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
