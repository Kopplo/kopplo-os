# FoxESS

FoxESS hybrid inverters of the H3 and H1 families over Modbus: solar, battery and grid.

**In Home Assistant:** [foxess_modbus](https://github.com/nathanmarlor/foxess_modbus), from the community  
**Compared with:** the version of December 2026 (`94252f0`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

FoxESS hybrid inverters of the H3 and H1 families over Modbus.

## Prerequisites

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The number of the inverter is usually 247. Choose your model in the settings.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **FoxESS** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the inverter**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Model**: One of: H3, H1. `H3` from the start.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 247 from the start.
- **Connected through an RS485 adapter that passes on Modbus RTU**: Turn this on when the device has RS485 and is reached through an adapter that passes the bytes on as they are (Modbus RTU over TCP). On from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power, string 1 to 2** (W)
- **Power from the grid, phase 1 to 3** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Solar power** (W)
- **Power from the grid** (W)

### Numbers

- **Keep in the battery**: 10 to 100 %

### Selects

- **Mode**: Self use, Feed-in first, Back-up

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save the battery for the expensive hours

- **When** the electricity price is among the cheapest hours
- **Then** set *Mode* to the mode that charges or waits
- **Afterwards** set it back to the usual mode

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration for FoxESS over Modbus; *foxess_modbus* of the community reads the same registers and knows more models. Here the mode and the reserve can be changed.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **FoxESS** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
