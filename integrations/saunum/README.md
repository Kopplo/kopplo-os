# Saunum

Saunum sauna climate units: session, temperature, fan, lamp, door and alarms.

**In Home Assistant:** [Saunum](https://www.home-assistant.io/integrations/saunum/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Saunum sauna climate units.

## Prerequisites

Switch on Modbus TCP in the control unit's network settings. Starting a session must be allowed in the settings here. **Look inside the sauna before it is started.** In many countries a sauna may only be started from afar with a door guard.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Saunum** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the sauna**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.
- **Allow the hub to start the sauna**: Off from the start: then the hub can turn it off but never on.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Time in use** (s)
- **Heater elements on**

### Binary sensors

- **Door**: on when open
- **Alarm: door open**: on when something is wrong
- **Alarm: door sensor**: on when something is wrong
- **Alarm: overheating guard**: on when something is wrong
- **Alarm: control unit too hot**: on when something is wrong
- **Alarm: temperature sensor shorted**: on when something is wrong
- **Alarm: temperature sensor missing**: on when something is wrong

### Switches

- **Session**
- **Lamp**

### Numbers

- **Length of the session**: 60 to 1080 min
- **The fan runs for**: 0 to 20 min
- **Wanted temperature**: 40 to 100 °C

### Selects

- **Fan**: Off, Low, Medium, High

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Door* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Light at dusk

- **When** the sun sets
- **Then** turn on *Lamp*
- **Afterwards** turn it off at 23:00

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values and controls. The automatic water throwing and infrared are left out. There, starting needs no permission.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Saunum** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
