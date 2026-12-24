# Zendure SolarFlow

Zendure SolarFlow 800, 1600 and 2400 with batteries, over the home network: solar, battery, charge level and limits.

**In Home Assistant:** [zendure-ha](https://github.com/zendure/zendure-ha), from the community  
**Compared with:** version 1.0.0 (`0b7b848`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Zendure SolarFlow 800, 1600 and 2400 with batteries, over the home network.

## Prerequisites

The local interface is off in newer firmware until you add a HEMS in the Zendure app and leave it again. The older Hub 1200, Hub 2000 and Ace speak MQTT instead.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Zendure SolarFlow** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the device**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power** (W)
- **Battery** (%)
- **Power to the house** (W)
- **Power from the grid to the battery** (W)
- **Solar power, input 1 to 2** (W)
- **Status**
- **Power from the battery** (W)

### Numbers

- **Highest power to the house**: 0 to 2400 W
- **Highest power from the grid**: 0 to 2400 W
- **Charge to**: 70 to 100 %
- **Keep at least**: 0 to 50 %

### Selects

- **Mode**: Charge from the grid, Give to the house

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save the battery for the expensive hours

- **When** the electricity price is among the cheapest hours
- **Then** set *Mode* to the mode that charges or waits
- **Afterwards** set it back to the usual mode

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Zendure* uses the same interface and Zendure's cloud. The device remembers every limit in its memory, so do not change them every few seconds.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Zendure SolarFlow** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
