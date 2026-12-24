# Home Assistant

Shows and controls chosen things from a Home Assistant at home, for those who have both.

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Prerequisites

In Home Assistant, open your profile, *Security*, and make a *Long-lived access token*. Find the entity IDs under *Developer tools*, *States*, and type those you want, such as `sensor.outdoor_temperature, switch.pump`. At most 30.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Home Assistant** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of Home Assistant (with :8123 if nothing else)**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Long-lived access token**: Kept on the hub only, and never shown again.
- **Entity IDs, with a comma between**
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Temperature** (°C)

### Binary sensors

- **Door**: on when open

### Switches

- **Pump**

### Numbers

- **Wanted temperature**: 7 to 30 °C
- **Goal**: 0 to 10

### Selects

- **House**: Home, Away

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Door* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

For homes with both: the hub can use what only Home Assistant can reach, such as Zigbee devices or an integration that the hub lacks. The other way round, Home Assistant can read the hub through its API. It uses HTTP at home; with HTTPS on Home Assistant, use its address without it.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Long-lived access token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Home Assistant** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
