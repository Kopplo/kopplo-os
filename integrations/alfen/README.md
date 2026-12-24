# Alfen Eve

Alfen Eve chargers over Modbus: status, power, energy and highest current.

**In Home Assistant:** [alfen_wallbox](https://github.com/leeyuentuen/alfen_wallbox), from the community  
**Compared with:** version 3.0.0 (`02d35d5`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Alfen Eve chargers over Modbus.

## Prerequisites

The charger needs the licence *Active load balancing*. Turn it on in Alfen's service program, choose *Energy Management System* as the source, and set the validity time (TCP/IP EMS) to 300 seconds. The first socket has number 1, the second number 2.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Alfen Eve** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the charger**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Status**

### Numbers

- **Highest current**: 0 to 32 A

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Highest current* by a step
- **Afterwards** lower it again when power is bought

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community has one that reads the charger's web page. The status is the letter of the standard: A no car, B connected, C charging, E and F fault. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. The charger forgets an order after its validity time and goes back to its safe current, so the hub repeats it every 25 seconds.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Alfen Eve** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
