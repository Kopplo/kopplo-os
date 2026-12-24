# ABB Terra AC

ABB Terra AC wallboxes over Modbus: status, power, energy and highest current.

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

ABB Terra AC wallboxes over Modbus.

## Prerequisites

In ABB's TerraConfig app: turn on Modbus TCP (or RTU with an adapter) and set the charger as controlled by a local controller.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **ABB Terra AC** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the charger**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Connected through an RS485 adapter that passes on Modbus RTU**: Turn this on when the device has RS485 and is reached through an adapter that passes the bytes on as they are (Modbus RTU over TCP). Off from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Current, phase 1 to 3** (A)
- **Voltage, phase 1 to 3** (V)
- **Charging power** (W)
- **Energy this time** (kWh)
- **Current without contact** (A)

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

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. *Highest current* is the number an automation sets to follow the solar power or a cheap price: 0 pauses the charging, 6 A is the lowest a car understands. Without contact the charger goes back to its own fallback current, so the hub repeats the order every 30 seconds.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **ABB Terra AC** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
