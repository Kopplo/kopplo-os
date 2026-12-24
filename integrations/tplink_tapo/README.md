# TP-Link Tapo

Tapo plugs, power strips, lamps, light strips and the hub with its sensors, at home: on and off, power, energy, brightness, colour, temperature, doors and motion.

**In Home Assistant:** [TP-Link Smart Home](https://www.home-assistant.io/integrations/tplink/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Tapo plugs, power strips, lamps, light strips and the hub with its sensors, at home.

## Prerequisites

Set the device up in the Tapo app and give it a fixed address in the router. The integration needs the e-mail and the password of the TP-Link account, which stay in the hub; nothing is sent to TP-Link. In newer versions of the app, switch on **Me, Third-Party Services, Third-Party Compatibility**, or the device refuses. For Kasa devices use the integration TP-Link Kasa.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **TP-Link Tapo** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the device**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **E-mail of the TP-Link account**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Signal** (dBm)
- **Power** (W)
- **Energy today** (kWh)
- **Energy this month** (kWh)
- **Temperature** (°C)
- **Humidity** (%)
- **Battery** (%)

### Binary sensors

- **Too hot**: on when something is wrong
- **Open**: on when open
- **Battery low**: on when it is low

### Switches

- **On**

### Numbers

- **Brightness**: 1 to 100 %
- **Colour temperature**: 2500 to 6500 K
- **Colour**: 0 to 359 °
- **Strength of the colour**: 0 to 100 %
- **Set temperature**: 5 to 30 °C

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Open* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### Told when something is wrong

- **When** *Too hot* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Plugs, strips, lamps, the hub and its sensors and radiator knobs work as in Home Assistant's TP-Link integration. Left out are cameras, vacuums, light effects, wall dimmers' fine settings and updates of the devices.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **TP-Link Tapo** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
