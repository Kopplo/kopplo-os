# Dantherm and Pluggit

Dantherm HCV and HCH, Pluggit and Bosch Vent ventilation units over Modbus: temperatures, humidity, fans, filter and mode.

**In Home Assistant:** [dantherm](https://github.com/Tvalley71/dantherm), from the community  
**Compared with:** the version of December 2026 (`7c7b6d5`)  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Dantherm HCV and HCH, Pluggit and Bosch Vent ventilation units over Modbus.

## Prerequisites

The unit needs a network cable. Modbus TCP is on from the start. Only one program at a time can talk to the unit.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Dantherm and Pluggit** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the ventilation unit**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Supply fan** (rpm)
- **Extract fan** (rpm)
- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **Room** (°C)
- **Humidity** (%)
- **Bypass**
- **VOC** (ppm)
- **Status**
- **Alarm number**
- **Days to a new filter** (d)

### Numbers

- **Fan step**: 0 to 4

### Selects

- **Mode**: Automatic, Manual, Week program

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

### Less air while you are away

- **When** the workday sensor is on and it is 08:00
- **Then** lower *Mode*
- **Afterwards** raise it at 16:00

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *Dantherm* reads the same registers. Boost, the week program and accessories (HAC) are left out. The fan step works when the mode is Manual.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Dantherm and Pluggit** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
