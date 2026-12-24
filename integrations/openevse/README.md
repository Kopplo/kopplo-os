# OpenEVSE

OpenEVSE and Emonevse chargers over the home network: status, power, energy, current and on or off.

**In Home Assistant:** [OpenEVSE](https://www.home-assistant.io/integrations/openevse/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

OpenEVSE and Emonevse chargers over the home network.

## Prerequisites

The Wi-Fi module needs firmware 4 or later. Fill in the user name and password only when you have set them in the charger.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **OpenEVSE** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the charger**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name, if the charger asks for one**: The one you sign in with. Can be left empty.
- **Password, if the charger asks for one**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Charging current** (A)
- **Mains voltage** (V)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Temperature** (°C)
- **Charging power** (W)

### Binary sensors

- **Car connected**: on when plugged in

### Switches

- **Charging allowed**

### Numbers

- **Highest current**: 6 to 48 A

## Examples

Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge with the sun

- **When** *Power from the grid* of your meter is below -1,400 W for 2 minutes
- **Then** raise *Highest current* by a step
- **Afterwards** lower it again when power is bought

### Charge when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** turn on *Charging allowed*
- **Afterwards** turn it off

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *OpenEVSE* integration uses the same interface and has more values of the inner workings. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. What the hub sets counts as a manual change in the charger and stays until the car is unplugged or you clear it in the charger's page.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **OpenEVSE** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
