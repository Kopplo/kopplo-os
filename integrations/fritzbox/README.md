# FRITZ!Box smart home

Smart home devices at an AVM FRITZ!Box (DECT and Zigbee): plugs with metering, radiator thermostats, lamps, blinds, door sensors and buttons, read and controlled.

**In Home Assistant:** [FRITZ!SmartHome](https://www.home-assistant.io/integrations/fritzbox/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Smart home devices at an AVM FRITZ!Box (DECT and Zigbee).

## Prerequisites

In the FRITZ!Box: *System, FRITZ!Box Users*, make a user for the hub that may use *Smart Home* and nothing else. The password must be of letters and digits.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **FRITZ!Box smart home** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the FRITZ!Box**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address. `fritz.box` from the start.
- **User name**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Battery** (%)

### Binary sensors

- **In contact**: on while connected
- **Open window**: on when open
- **Problem**: on when something is wrong
- **Open or alarm**: on when open

### Switches

- **On**

### Numbers

- **Set temperature**: 8 to 28 °C
- **Closed**: 0 to 100 %
- **Brightness**: 0 to 100 %

### Selects

- **Mode**: Comfort, Saving, Off, Fully open
- **Move**: Open, Close, Stop

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Open window* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Told when something is wrong

- **When** *Problem* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same devices as Home Assistant's *FRITZ!SmartHome*. Colours of lamps, templates and routines are not here. The internet connection and the phone are other parts of Home Assistant's FRITZ!Box support.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **FRITZ!Box smart home** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
