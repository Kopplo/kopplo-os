# go-e Charger

Car charger from go-e, read directly over the home network: status, power and energy, and if you want also start, stop and current. Turn on "Local HTTP API v2" in the go-e app first.

**In Home Assistant:** [ha-goecharger-api2](https://github.com/marq24/ha-goecharger-api2), from the community  
**Compared with:** version 2026.11.3 (`f62d723`)  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

Car charger from go-e, read directly over the home network.

## Prerequisites

Switch on *Local HTTP API v2* in the go-e app, under Internet, Advanced settings.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **go-e Charger** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the charger**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Charger status**
- **Charging power** (W)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Charging current, phase 1 to 3** (A)

### Binary sensors

- **Allowed to charge**

### Numbers

- **Current limit**: 6 to 32 A

### Selects

- **Charging mode**: Automatic, Stopped, Charge

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Current limit* by a step
- **Afterwards** lower it again when power is bought

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *go-eCharger API2* uses the same interface and has nearly every setting of the charger. This one has what automations need. *Current limit* is the number an automation sets to follow the solar power or a cheap price.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **go-e Charger** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
