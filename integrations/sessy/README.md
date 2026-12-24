# Sessy

Sessy home batteries over the home network: charge level, power, strategy and setpoint.

**In Home Assistant:** [ha-sessy](https://github.com/PimDoos/ha-sessy), from the community  
**Compared with:** version 1.0.8 (`e33c750`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Sessy home batteries over the home network.

## Prerequisites

The user name and password are on the sticker on the battery. Give the battery a fixed address in your router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Sessy** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the battery**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name on the sticker**: The one you sign in with.
- **Password on the sticker**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Power from the battery** (W)
- **Status**
- **Solar power, phase 1** (W)

### Numbers

- **Setpoint**: -2200 to 1700 W

### Selects

- **Strategy**: Follow the house, Follow the prices, Eco, Setpoint, Rest

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Sessy* uses the same interface and has the P1 dongle and the settings too. The setpoint only counts with the strategy *Setpoint*: plus gives power, minus charges.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password on the sticker* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Sessy** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
