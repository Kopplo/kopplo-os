# Tibber Homevolt

Tibber's Homevolt battery on the home network: charge, power, energy, what grid and solar meters say. With local control on, tell it to charge, discharge or rest.

**In Home Assistant:** [Homevolt](https://www.home-assistant.io/integrations/homevolt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Tibber's Homevolt battery on the home network.

## Prerequisites

Find the battery's address in your router. If it asks for a password, it is the one you chose for its own page.

Tibber normally steers the battery. Only when **Local control** is on does it listen to the hub, and then Tibber's plan and grid services stop until you turn it off again. Reading works all the time.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Tibber Homevolt** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Homevolt**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password, when it has one**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **Battery power, plus is discharging** (W)
- **State**
- **Temperature** (°C)
- **Frequency** (Hz)
- **Can charge with** (W)
- **Can discharge with** (W)
- **Energy left in it** (kWh)
- **Error**
- **Solar power** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Grid, plus is buying** (W)
- **Energy from the grid** (kWh)
- **Energy to the grid** (kWh)

### Switches

- **Local control**

### Numbers

- **With the power**: 200 to 12000 W

### Selects

- **The battery shall**: Rest, Charge, Discharge, Charge from the sun

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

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

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Homevolt* reads the same values. The orders are those of *homevolt-local* from the community, in a simpler form: one order at a time instead of a schedule.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Tibber Homevolt** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
