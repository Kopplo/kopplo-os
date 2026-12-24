# sonnenBatterie

sonnenBatterie over the home network: solar, house, grid, charge level, mode and reserve.

**In Home Assistant:** [ha_sonnenbatterie](https://github.com/weltmeyer/ha_sonnenbatterie), from the community  
**Compared with:** version 2026.12.3 (`71d809a`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

sonnenBatterie over the home network.

## Prerequisites

In the battery's own web page, sign in and open *Software integration*: turn on the JSON API, for reading and also for writing if you want to change something, and copy the token.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **sonnenBatterie** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the battery**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Token for the JSON API**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power** (W)
- **Power to the house** (W)
- **Power from the grid** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Energy in the battery** (kWh)
- **Status**

### Numbers

- **Reserve**: 0 to 100 %

### Selects

- **Mode**: Manual, Self use, Time of use, Optimised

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

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *sonnenbatterie* uses the same interface. Charging with a fixed power is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Token for the JSON API* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **sonnenBatterie** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
