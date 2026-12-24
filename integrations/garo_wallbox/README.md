# Garo Wallbox

Garo GLB, GLB+ and LS4 wallboxes over the home network: status, power, energy, mode and highest current.

**In Home Assistant:** [garo_wallbox](https://github.com/sockless-coding/garo_wallbox), from the community  
**Compared with:** version 2026.9.0 (`8a978d2`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Garo GLB, GLB+ and LS4 wallboxes over the home network.

## Prerequisites

The wallbox must be connected to the home network, by cable or Wi-Fi. With firmware before 1.3 write the address with the port, such as `192.168.1.50:2222`. The newer Garo Entity uses OCPP instead: take the integration *OCPP charger*.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Garo Wallbox** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the wallbox**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Charging power** (W)
- **Charging current** (A)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Temperature** (°C)

### Numbers

- **Highest current**: 6 to 16 A

### Selects

- **Mode**: On, Off, Timetable

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Highest current* by a step
- **Afterwards** lower it again when power is bought

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Garo Wallbox* uses the same interface and also has the load balancing, the lock of the cable and the timetable. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. The wallbox remembers the limit in its timetable, which the hub overwrites with one for the whole day.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Garo Wallbox** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
