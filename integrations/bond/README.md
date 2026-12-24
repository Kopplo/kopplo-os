# Bond

Bond Bridge and Smart by Bond: ceiling fans, their lamps, motor shades, fireplaces and other things with a remote, at home.

**In Home Assistant:** [Bond](https://www.home-assistant.io/integrations/bond/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Bond Bridge and Smart by Bond.

## Prerequisites

The token stands in the Bond Home app, in the settings of the bridge under Advanced Settings. Bond only sends to most things and does not hear back, so what is shown is what it believes: it is wrong after the old remote has been used.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Bond** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Bond**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Token**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Switches

- **On**
- **Lamp**

### Numbers

- **Speed**: 1 to 6
- **Brightness**: 1 to 100 %
- **Open**: 0 to 100 %
- **Flame**: 1 to 100 %

### Selects

- **Direction**: Forward, Reverse

### Buttons

- **Stop**
- **Open**
- **Close**
- **Preset**

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Fans, lamps, shades, fireplaces and generic devices, as in Home Assistant. New devices are found after a restart of the integration. Left out are groups, tilting, up and down lamps on their own, telling Bond that it is wrong, and news over UDP (it is asked every half minute instead).

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Token* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Bond** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
