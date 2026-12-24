# Kostal Plenticore

Kostal Plenticore and Piko IQ inverters over Modbus TCP: solar, house, grid and battery.

**In Home Assistant:** [Kostal Plenticore Solar Inverter](https://www.home-assistant.io/integrations/kostal_plenticore/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Kostal Plenticore and Piko IQ inverters over Modbus TCP.

## Prerequisites

Turn on Modbus in the inverter's own web page under *Settings → Modbus / SunSpec (TCP)*, with byte order *little-endian (CDAB)*, which is the default. The number of the inverter is 71 and the port 1502; write the address with the port, such as 192.168.1.50:1502.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Kostal Plenticore** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the inverter**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 71 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power from the solar strings** (W)
- **House, from the battery** (W)
- **House, from the grid** (W)
- **House, from the sun** (W)
- **Power from the inverter** (W)
- **Power from the grid** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar energy today** (kWh)
- **Battery** (%)
- **Power from the battery** (W)

This integration only reads. Nothing can be changed with it.

## Examples

Start the car charger or the water heater when the sun gives more than the house needs.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Use the surplus

- **When** *House, from the grid* is below -1,500 W for 5 minutes
- **Then** turn on something that needs much power
- **Afterwards** turn it off when power is bought

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Kostal Plenticore* integration logs in to the inverter's web page and can change the battery's reserve. This one uses Modbus without a password and reads only.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Kostal Plenticore** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
