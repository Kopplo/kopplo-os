# Anker SOLIX

Anker SOLIX Solarbank Max AC and X1 over Modbus: battery, grid, solar and charge level.

**In Home Assistant:** [ha-anker-solix](https://github.com/thomluther/ha-anker-solix), from the community  
**Compared with:** version 3.9.2.2 (`6cc67ec`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Anker SOLIX Solarbank Max AC and X1 over Modbus.

## Prerequisites

Turn on Modbus TCP for the battery in the Anker app.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Anker SOLIX** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the battery**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Model**: One of: Solarbank Max, X1. `Solarbank Max` from the start.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power, own panels** (W)
- **Solar power, other inverters** (W)
- **Power from the battery** (W)
- **Power from the grid** (W)
- **Battery** (%)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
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

The hub asks the device for new values every 20 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Anker Solix* uses Anker's cloud and MQTT. This one asks the battery itself and reads only.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Anker SOLIX** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
