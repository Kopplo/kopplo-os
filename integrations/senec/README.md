# SENEC.Home

SENEC battery systems (V2.1, V3 and Home 4 with a local page): charge, power of battery, home, sun and grid.

**In Home Assistant:** [ha-senec-v3](https://github.com/marq24/ha-senec-v3), from the community  
**Compared with:** version 2026.12.0 (`6a6c549`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

SENEC battery systems (V2.1, V3 and Home 4 with a local page).

## Prerequisites

Give the SENEC a fixed address in the router. Open that address in a browser: if a page with the power flow is shown, it works. The newest *Home.4* systems have no page and are not reached.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **SENEC.Home** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the SENEC**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Battery power, plus is discharging** (W)
- **Power used at home** (W)
- **Solar power** (W)
- **Grid, plus is buying** (W)
- **Voltage of the battery** (V)
- **State**
- **Temperature of the battery** (°C)

This integration only reads. Nothing can be changed with it.

## Examples

Start the car charger or the water heater when the sun gives more than the house needs.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Use the surplus

- **When** *Grid, plus is buying* is below -1,500 W for 5 minutes
- **Then** turn on something that needs much power
- **Afterwards** turn it off when power is bought

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The *SENEC.Home* integration from the community reads several hundred values, and also through SENEC's web service. Here the ones you use every day.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **SENEC.Home** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
