# Victron GX

Victron systems with a Cerbo GX, Venus GX or Ekrano over Modbus TCP: battery, grid, solar, house and the ESS settings.

**In Home Assistant:** [Victron GX](https://www.home-assistant.io/integrations/victron_gx/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Victron systems with a Cerbo GX, Venus GX or Ekrano over Modbus TCP.

## Prerequisites

Turn on *Settings → Services → Modbus TCP* on the GX device. The number is 100.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Victron GX** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the GX device**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 100 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power, phase 1 to 3** (W)
- **Solar power on the grid side, phase 1 to 3** (W)
- **House, phase 1 to 3** (W)
- **Power from the grid, phase 1 to 3** (W)
- **Battery voltage** (V)
- **Power from the battery** (W)
- **Battery** (%)
- **Solar power from the chargers** (W)
- **Power from the grid** (W)
- **Power to the house** (W)
- **Solar power** (W)

### Numbers

- **Power to keep from the grid**: -10000 to 10000 W
- **Keep in the battery**: 0 to 100 %

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Use the surplus

- **When** *Solar power on the grid side, phase 1 to 3* is below -1,500 W for 5 minutes
- **Then** turn on something that needs much power
- **Afterwards** turn it off when power is bought

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Victron GX* integrations use MQTT or the same Modbus registers. The totals of the system are the same; the details of each device are not shown. The two ESS settings can be changed.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Victron GX** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
