# OCPP charger

Car chargers of many makes that speak OCPP 1.6: they connect to the hub instead of to the maker's cloud, over the home network. Power, energy and state, start and stop, and the current limit. A charger has one such server, so its maker's own service may stop working.

**In Home Assistant:** [ocpp](https://github.com/lbbrhzn/ocpp), from the community  
**Compared with:** version 0.11.2 (`a272e46`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, changes come at once

## Supported devices

Car chargers of many makes that speak OCPP 1.6.

## Prerequisites

1. Write the hub's address, as the integration shows it, in the charger's settings as OCPP server or central system: `ws://address-of-the-hub:9000`.
2. A charger has only one such server. The maker's own cloud functions, or a payment service, stop while it is connected here.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **OCPP charger** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Your chargers, among those that have tried to connect**: Can be left empty.
- **Password, if the charger can use one (OCPP security profile 1)**: Kept on the hub only, and never shown again. Can be left empty.
- **Largest current for the current limit (A)**: From 6 to 80, 16 from the start.
- **Accept every charging card**: On from the start.
- **Port**: Change it only when the device or the program uses another one. `9000` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Power** (W)
- **Current L1** (A)
- **Voltage L1** (V)
- **Car battery** (%)

### Switches

- **Charging**

### Numbers

- **Current limit**: 6 to 32 A

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Current limit* by a step
- **Afterwards** lower it again when power is bought

### Charge when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** turn on *Charging*
- **Afterwards** turn it off

## Data updates

The hub keeps a connection open, and the device tells about changes at once. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *OCPP* does the same, with OCPP 1.6 and also 2.0.1. This one speaks 1.6: state, power, energy, current and voltage of each phase, start, stop and current limit. Reservations, timetables and firmware updates are left out. *Current limit* is the number an automation sets to follow the solar power or a cheap price.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **OCPP charger** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
