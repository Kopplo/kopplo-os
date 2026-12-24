# evcc

Everything evcc controls: solar, battery, grid, and for each charging point the mode, the car and the limits.

**In Home Assistant:** [ha-evcc](https://github.com/marq24/ha-evcc), from the community  
**Compared with:** version 2026.12.5 (`3a17eea`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Everything evcc controls.

## Prerequisites

evcc runs on another computer at home. Write its address; the port is 7070 when you leave it out. A password in evcc protects its settings, not these values.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **evcc** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of evcc**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power** (W)
- **Power from the grid** (W)
- **Power to the house** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Electricity price** (SEK/kWh)
- **Charging power** (W)
- **Energy this time** (kWh)
- **Car**
- **Battery of the car** (%)
- **Range** (km)

### Binary sensors

- **Car connected**: on when plugged in
- **Charging**: on while it charges

### Numbers

- **Charge to**: 0 to 100 %
- **Lowest current**: 6 to 32 A
- **Highest current**: 6 to 32 A

### Selects

- **Mode**: Off, Solar only, Least and solar, Fast

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Lowest current* by a step
- **Afterwards** lower it again when power is bought

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *evcc intg* uses the same interface and has many more settings.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **evcc** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
