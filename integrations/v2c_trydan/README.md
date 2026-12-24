# V2C Trydan

V2C Trydan charger over the home network: status, power, current, pause and lock.

**In Home Assistant:** [V2C](https://www.home-assistant.io/integrations/v2c/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

V2C Trydan charger over the home network.

## Prerequisites

The charger has to be on the home network. Nothing to turn on.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **V2C Trydan** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the charger**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Charging power** (W)
- **Energy this time** (kWh)
- **Charging time** (s)
- **Power to the house** (W)
- **Solar power** (W)
- **Battery power** (W)

### Switches

- **Pause**
- **Lock**
- **Follow the timer**
- **Follow the house**
- **Pause following the house**

### Numbers

- **Charging current**: 6 to 32 A
- **Lowest current**: 6 to 32 A
- **Highest current**: 6 to 32 A

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Charging current* by a step
- **Afterwards** lower it again when power is bought

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *V2C* integration uses the same addresses. The brightness of the lamps and the mode of the phases are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **V2C Trydan** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
