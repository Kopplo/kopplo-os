# Mill heaters

Mill heaters of the third generation and the Mill Wi-Fi socket over the home network: temperature, wanted temperature, mode and power.

**In Home Assistant:** [Mill](https://www.home-assistant.io/integrations/mill/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Mill heaters of the third generation and the Mill Wi-Fi socket over the home network.

## Prerequisites

Only heaters of the third generation have a connection at home. In the Mill app, open the heater's settings and turn on *Local API*, then look up its address there. Add this integration once for each heater.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Mill heaters** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the heater**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Power** (W)
- **Heats at** (%)

### Numbers

- **Wanted temperature**: 5 to 35 °C

### Selects

- **Mode**: On, Weekly program, The heater's own, Off

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Wanted temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local connection as in Home Assistant's *Mill* integration. Heaters of the first and second generation go only through Mill's cloud, which this one does not use. Calibration and limits are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Mill heaters** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
