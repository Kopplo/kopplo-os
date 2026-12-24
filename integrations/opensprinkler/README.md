# OpenSprinkler

OpenSprinkler: every station with watering on and off, the programs, rain delay, water level and rain sensor.

**In Home Assistant:** [hass-opensprinkler](https://github.com/vinteo/hass-opensprinkler), from the community  
**Compared with:** version 2.2.4 (`99d95e9`)  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** At home, read now and then

## Supported devices

OpenSprinkler.

## Prerequisites

Use the same password as on OpenSprinkler's own page (`opendoor` when it is new). The hub finds it by itself when it announces itself, otherwise look up its address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **OpenSprinkler** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of OpenSprinkler**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password**: Kept on the hub only, and never shown again.
- **Water for (minutes) when a station is turned on**: From 1 to 240, 10 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Binary sensors

- **Rain sensor**: on when it is wet

### Switches

- **Watering allowed**
- **Front lawn**
- **Hedge**

### Numbers

- **Rain delay**: 0 to 168 h
- **Water level**: 0 to 250 %

### Buttons

- **Stop all watering**
- **Run Lawn**

## Examples

Leave out the watering when rain is on its way, or send the mower home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Water where it should not be

- **When** *Rain sensor* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### No watering in the rain

- **When** the rain expected today is more than 5 mm
- **Then** turn off *Watering allowed*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration also shows each station's next start, the use of water and current, and can turn single stations and programs off for good. That is done here on OpenSprinkler's own page.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **OpenSprinkler** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
