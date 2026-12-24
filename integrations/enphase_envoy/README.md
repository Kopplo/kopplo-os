# Enphase Envoy

Enphase IQ Gateway (Envoy) on the home network: solar, house, grid and battery.

**In Home Assistant:** [Enphase Envoy](https://www.home-assistant.io/integrations/enphase_envoy/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home and internet, read now and then

## Supported devices

Enphase IQ Gateway (Envoy) on the home network.

## Prerequisites

For gateways with firmware 7 or later. You need the account of the owner. The serial number is on the gateway and in the app. The gateway shows a certificate that it made itself; the hub accepts that only on the home network.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Enphase Envoy** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the gateway**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Serial number of the gateway**
- **E-mail of your Enphase account**: The one you sign in with.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar energy today** (kWh)
- **Power to the house** (W)
- **Energy used** (kWh). It counts up, for the use of a day or a month.
- **Energy used today** (kWh). It counts up, for the use of a day or a month.
- **Power from the grid** (W)
- **Mains voltage** (V)
- **Battery** (%)
- **Energy in the battery** (kWh)
- **Reserve** (%)

This integration only reads. Nothing can be changed with it.

## Examples

Start the car charger or the water heater when the sun gives more than the house needs.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Use the surplus

- **When** *Power from the grid* is below -1,500 W for 5 minutes
- **Then** turn on something that needs much power
- **Afterwards** turn it off when power is bought

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Enphase Envoy* integration does the same, also with the cloud only for the token, and has each inverter and the settings of the battery as well.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Enphase Envoy** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
