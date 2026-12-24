# Gree and brands made by Gree

Air conditioners and heat pumps from Gree and its brands (Sinclair, Cooper&Hunter, Tosot, Daitsu, Trane and more) on the home network: temperature, mode, fan, flaps and extras.

**In Home Assistant:** [Gree Climate](https://www.home-assistant.io/integrations/gree/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Air conditioners and heat pumps from Gree and its brands (Sinclair, Cooper&Hunter, Tosot, Daitsu, Trane and more) on the home network.

## Prerequisites

The air conditioner must already be on your Wi-Fi, by the *Gree+* app or the maker's own. Give it a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Gree and brands made by Gree** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the air conditioner**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Room temperature** (°C)

### Switches

- **On**
- **Light on the panel**
- **Quiet**
- **Turbo**
- **Fresh air**
- **Dries itself after**
- **Air cleaning**
- **Saving**
- **Sleep**

### Numbers

- **Set temperature**: 16 to 30 °C

### Selects

- **Mode**: Automatic, Cool, Dry, Fan, Heat
- **Fan**: Automatic, Low, Medium low, Medium, Medium high, High
- **Flap, up and down**: Default, Swing, Upper, Upper middle, Middle, Lower middle, Lower
- **Flap, sideways**: Default, Swing, Left, Left middle, Middle, Right middle, Right

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Less air while you are away

- **When** the workday sensor is on and it is 08:00
- **Then** lower *On*
- **Afterwards** raise it at 16:00

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local language as Home Assistant's *Gree Climate*, for both ways of locking what is said. Units behind a gateway of many are not here.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Gree and brands made by Gree** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
