# Niko Home Control I

Lights, dimmers, blinds, fans and scenes of Niko Home Control I, over the network at home.

**In Home Assistant:** [Niko Home Control](https://www.home-assistant.io/integrations/niko_home_control/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, changes come at once

## Prerequisites

Only for the first generation, Niko Home Control I, with its IP interface or gateway on the network at home. The second generation speaks MQTT with a certificate of its own and does not work with this.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Niko Home Control I** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the controller**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Binary sensors

- **Open**: on when open

### Switches

- **On**
- **Light**

### Numbers

- **Brightness**: 0 to 100 %
- **Speed**: 0 to 100 %

### Buttons

- **Start**
- **Open**
- **Close**
- **Stop**

## Examples

Turn things on by time, price or another value.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Open* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub keeps a connection open, and the device tells about changes at once. To be sure, it also asks every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as in Home Assistant, by the same way. Thermostats are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Niko Home Control I** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
