# Shelly

Switches, dimmers, covers, thermostats, chargers, meters and sensors from Shelly, all generations, read directly over the home network. No cloud.

**In Home Assistant:** [Shelly](https://www.home-assistant.io/integrations/shelly/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** RGBW2  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Prerequisites

1. Usually the hub finds the devices by itself. Otherwise write their addresses, with commas between them.
2. A device with a password cannot be read yet.
3. Battery devices sleep and do not answer: let them call the integration *Webhook*, or use *Bluetooth* for Shelly BLU.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Shelly** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Addresses, with commas between them (at most 8)**
- **Password, if the devices have one**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Power, phase A** (W)
- **Power 1 to 2** (W)
- **Energy 1 to 2** (kWh)
- **Temperature** (°C)

### Switches

- **Switch**
- **Switch 1 to 2**

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local interfaces as Home Assistant's *Shelly* integration, first generation (HTTP) and later ones (RPC). Home Assistant keeps a connection open and hears changes at once; this one asks at intervals. Covers show their position but are not moved from here. Colours, scripts, firmware updates and presses on buttons are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Shelly** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
