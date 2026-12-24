# Enigma2 (Dreambox, Vu+)

Satellite and cable receivers with Enigma2 and OpenWebif, such as Dreambox, Vu+ and GigaBlue: on and off, channel, program, recording, volume and changing channel.

**In Home Assistant:** [Enigma2 (OpenWebif)](https://www.home-assistant.io/integrations/enigma2/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, read now and then

## Supported devices

Satellite and cable receivers with Enigma2 and OpenWebif, such as Dreambox, Vu+ and GigaBlue.

## Prerequisites

The receiver needs the plugin **OpenWebif**, which most images already have. Give it a fixed address in the router. If the plugin asks for a login, write it here.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Enigma2 (Dreambox, Vu+)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the receiver**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name, if one is set**: The one you sign in with. Can be left empty.
- **Password, if one is set**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Source**
- **Title**
- **Program ends**

### Binary sensors

- **Recording**: on while it runs

### Switches

- **On**
- **Muted**

### Numbers

- **Volume**: 0 to 100 %

### Buttons

- **Next channel**
- **Previous channel**

## Examples

Turn everything off with one automation at night.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Everything off at night

- **When** it is 23:30
- **Then** turn off *On*

### Quieter in the evening

- **When** it is 21:00
- **Then** set *Volume* to 20 %

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

On and off, channel, program, recording, volume and mute, as in Home Assistant. Left out are the list of channels to choose from, pictures, deep sleep and messages on the screen.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Enigma2 (Dreambox, Vu+)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
