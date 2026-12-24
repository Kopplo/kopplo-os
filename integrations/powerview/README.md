# Hunter Douglas PowerView

PowerView blinds and shades from Hunter Douglas and Luxaflex, through their hub at home: how far they are open, tilt, battery and scenes.

**In Home Assistant:** [Hunter Douglas PowerView](https://www.home-assistant.io/integrations/hunterdouglas_powerview/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

PowerView blinds and shades from Hunter Douglas and Luxaflex, through their hub at home.

## Prerequisites

The hub is set up with the PowerView app, and must be on the same network. Choose which kind of hub it is: the third generation is called gateway. Asking for positions does not wake the shades, so the hub tells what it last knew.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Hunter Douglas PowerView** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the hub or gateway**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Kind of hub**: One of: Third generation (gateway), Second generation or older (hub). `Third generation (gateway)` from the start.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery**

### Numbers

- **Open**: 0 to 100 %
- **Tilt**: 0 to 100 %

### Buttons

- **Stop**
- **Close Lounge Room**
- **Close Bed 4**

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as in Home Assistant: position, second rail, tilt, battery and scenes. The first generation is read like the second. Left out are calibration, jogging, favourites and the signal of each shade.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Hunter Douglas PowerView** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
