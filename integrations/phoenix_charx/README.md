# Phoenix Contact CHARX

Chargers with the Phoenix Contact CHARX controller, such as LadeFoxx and Veton.

**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Prerequisites

Turn on Modbus TCP in the controller's web page and set the release of the charging point to *Modbus*. A station with several outlets has one number for each.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Phoenix Contact CHARX** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the charger**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Number of the outlet**: From 1 to 12, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Charging power** (W)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Energy this time** (kWh)
- **Status**

### Switches

- **Charging allowed**

### Numbers

- **Charging current**: 6 to 32 A

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Charging current* by a step
- **Afterwards** lower it again when power is bought

### Charge when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** turn on *Charging allowed*
- **Afterwards** turn it off

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. The status is the letter of the standard: A no car, B connected, C charging, E and F fault.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Phoenix Contact CHARX** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
