# Tesla Powerwall

The Powerwall through its gateway on the home network: charge, power of battery, home, sun and grid, energy, and whether the grid is there.

**In Home Assistant:** [Tesla Powerwall](https://www.home-assistant.io/integrations/powerwall/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

The Powerwall through its gateway on the home network.

## Prerequisites

The password is the last five characters of the one on the gateway's label, or the one you chose. Give the gateway a fixed address in the router. A Powerwall 3 answers only when the hub is on the gateway's own network.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tesla Powerwall** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the gateway**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password of the gateway**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery power, plus is discharging** (W)
- **Power used at home** (W)
- **Solar power** (W)
- **Grid, plus is buying** (W)
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Energy from the grid** (kWh)
- **Energy to the grid** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Energy used at home** (kWh). It counts up, for the use of a day or a month.
- **Battery** (%)

### Binary sensors

- **The grid is there**: on when there is power

This integration only reads. Nothing can be changed with it.

## Examples

Start the car charger or the water heater when the sun gives more than the house needs.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Use the surplus

- **When** *Grid, plus is buying* is below -1,500 W for 5 minutes
- **Then** turn on something that needs much power
- **Afterwards** turn it off when power is bought

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local values as Home Assistant's *Tesla Powerwall*. Going off the grid by a switch is left out on purpose. Settings such as the reserve are changed in Tesla's app.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password of the gateway* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tesla Powerwall** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
