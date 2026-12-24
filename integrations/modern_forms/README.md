# Modern Forms fans

Modern Forms and WAC ceiling fans with Wi-Fi: fan, speed, direction, light, brightness, breeze and away mode.

**In Home Assistant:** [Modern Forms](https://www.home-assistant.io/integrations/modern_forms/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Modern Forms and WAC ceiling fans with Wi-Fi.

## Prerequisites

For fans with their own Wi-Fi, set up with the maker's app. The light is only shown for fans that have one.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Modern Forms fans** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the fan**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Switches

- **Fan**
- **Turn the other way**
- **Light**
- **Breeze**
- **Away mode**
- **Learns your habits**

### Numbers

- **Speed**: 1 to 6
- **Brightness**: 1 to 100 %
- **Breeze speed**: 1 to 3

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Light at dusk

- **When** the sun sets
- **Then** turn on *Light*
- **Afterwards** turn it off at 23:00

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same controls. The sleep timers of fan and light are left out; the add-on *Timer* does the same.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Modern Forms fans** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
