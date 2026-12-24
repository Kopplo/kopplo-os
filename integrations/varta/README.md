# VARTA home battery

VARTA pulse, element and link batteries over Modbus: battery, grid and charge level.

**In Home Assistant:** [varta_storage](https://github.com/weaseel/varta_storage), from the community  
**Compared with:** the version of December 2026 (`acc0f7c`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

VARTA pulse, element and link batteries over Modbus.

## Prerequisites

The battery answers on port 502 without any setting. Its number is 255.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **VARTA home battery** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the battery**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 255 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Power from the battery** (W)
- **Battery** (%)
- **Power from the grid** (W)
- **Solar power** (W)

This integration only reads. Nothing can be changed with it.

## Examples

Start the car charger or the water heater when the sun gives more than the house needs.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Use the surplus

- **When** *Power from the grid* is below -1,500 W for 5 minutes
- **Then** turn on something that needs much power
- **Afterwards** turn it off when power is bought

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *VARTA Storage* reads the same registers. Solar power is there only when the battery has a sensor for it. Reading only.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **VARTA home battery** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
