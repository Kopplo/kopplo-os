# AhoyDTU

Hoymiles micro inverters through an AhoyDTU: power and energy of each inverter and panel, on and off, and a power limit.

**In Home Assistant:** [ahoy](https://github.com/lumapu/ahoy), from the community  
**Compared with:** the version of December 2026 (`43a9d45`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Hoymiles micro inverters through an AhoyDTU.

## Prerequisites

The AhoyDTU must be on the home network. If its page has a password for settings, write it here to be able to change things.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **AhoyDTU** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the AhoyDTU**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password, when it has one**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Energy today** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Voltage** (V)
- **Current** (A)
- **Frequency** (Hz)
- **Temperature** (°C)
- **Power from the panels** (W)
- **East, power** (W)
- **East, energy today** (kWh)
- **East, voltage** (V)
- **West, power** (W)
- **West, energy today** (kWh)
- **West, voltage** (V)

### Binary sensors

- **In contact**: on while connected

### Switches

- **On**

### Numbers

- **Give at most**: 2 to 100 %

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

AhoyDTU can also send its values over MQTT, which Home Assistant finds by itself; here it is asked directly. A limit is forgotten when the inverter has been dark, so that it never stays low by mistake. For the similar *OpenDTU* there is a package of its own.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **AhoyDTU** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
