# Carlo Gavazzi EM24 and EM340

Carlo Gavazzi electricity meters EM24, EM330, EM340 and ET340, directly over the network or through an RS485 adapter.

**In Home Assistant:** [Modbus](https://www.home-assistant.io/integrations/modbus/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Prerequisites

Choose the right family, because the energy stands in different places. The meter has RS485 and needs an adapter to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), leave that setting on; when it is a real Modbus gateway, turn it off.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Carlo Gavazzi EM24 and EM340** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the meter**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Family**: One of: EM330, EM340 and ET340, EM24. `EM330, EM340 and ET340` from the start.
- **Connected through an RS485 adapter that passes on Modbus RTU**: Turn this on when the device has RS485 and is reached through an adapter that passes the bytes on as they are (Modbus RTU over TCP). On from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Power, phase 1 to 3** (W)
- **Power** (W)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Look after the main fuse

- **When** *Current, phase 1 to 3* is above 16 A for 30 seconds
- **Then** lower the car charger or turn off the water heater
- **Afterwards** turn it on again when there is room

### Notice what uses much

- **When** *Power, phase 1 to 3* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant reads such a meter through its *Modbus* integration, where every register is written by hand in YAML. Here you only choose the meter.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Carlo Gavazzi EM24 and EM340** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
