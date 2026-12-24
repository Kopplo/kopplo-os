# P1 meter (DSMR)

Electricity meters with a P1 or HAN port that send DSMR texts, through a reader or serial adapter that passes them on over the home network. Power, energy, voltage and current for each phase, and a gas meter if there is one.

**In Home Assistant:** [DSMR Smart Meter](https://www.home-assistant.io/integrations/dsmr/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Prerequisites

1. Open the P1 or HAN port at your grid company, if it is closed. In Sweden and the Netherlands the port sends DSMR texts.
2. You need a reader that passes the texts on over the network as they are, for example a serial adapter with ser2net or an ESPHome stream server.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **P1 meter reader** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the reader**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `23` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Energy from the grid, tariff 1 to 2** (kWh)
- **Energy to the grid, tariff 1 to 2** (kWh)
- **Power from the grid** (kW)
- **Power to the grid** (kW)
- **Voltage L1** (V)
- **Voltage L2** (V)
- **Voltage L3** (V)
- **Current L1** (A)
- **Current L2** (A)
- **Current L3** (A)
- **Power L1** (kW)
- **Power to the grid L1** (kW)
- **Power L2** (kW)
- **Power L3** (kW)
- **Gas** (m³)
- **Water** (m³)

This integration only reads. Nothing can be changed with it.

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Look after the main fuse

- **When** *Current L1* is above 16 A for 30 seconds
- **Then** lower the car charger or turn off the water heater
- **Afterwards** turn it on again when there is room

### Notice what uses much

- **When** *Power from the grid* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values at a pace that suits it. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same texts as Home Assistant's *DSMR Smart Meter* integration reads, over the network only and not from a USB cable. The values follow the hub's signs: plus at the grid is buying. Norwegian and Danish meters send another format (binary, sometimes encrypted), which is not covered; use a reader that speaks MQTT or ESPHome.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **P1 meter reader** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
