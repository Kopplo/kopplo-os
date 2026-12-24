# Swegon CASA

Swegon CASA ventilation units with Smart control over Modbus: temperatures, humidity, fans, mode, fireplace and travel.

**In Home Assistant:** [swegon_modbus](https://github.com/majorfrog/swegon_modbus), from the community  
**Compared with:** version 0.0.4 (`1bd6508`)  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Swegon CASA ventilation units with Smart control over Modbus.

## Prerequisites

The unit needs Swegon's Modbus accessory (RS485). Connect it to an adapter for the network: speed 38400, no parity, 1 stop bit from the factory; the bus number is set in the user panel.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Swegon CASA** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the ventilation unit**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Connected through an RS485 adapter that passes on Modbus RTU**: Turn this on when the device has RS485 and is reached through an adapter that passes the bytes on as they are (Modbus RTU over TCP). On from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **Room** (°C)
- **CO2** (ppm)
- **Humidity** (%)
- **Status**
- **Supply fan** (%)
- **Extract fan** (%)

### Binary sensors

- **Change the filter**
- **Alarm**

### Switches

- **Travelling mode**
- **Fireplace**

### Numbers

- **Temperature**: 13 to 25 °C

### Selects

- **Mode**: Stopped, Away, Home, Boost, Travelling

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Fresh air when it is needed

- **When** *CO2* is above 1,000 ppm for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 800 ppm

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

There are community projects for the same registers but no integration in Home Assistant itself. The automatic functions for humidity and CO2 are set on the unit's panel.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Swegon CASA** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
