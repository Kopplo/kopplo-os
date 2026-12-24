# Indevolt

Indevolt batteries for the balcony and home on the home network: charge, power, solar and energy; choose how it works, or charge and discharge with a power you set.

**In Home Assistant:** [Indevolt](https://www.home-assistant.io/integrations/indevolt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Indevolt batteries for the balcony and home on the home network.

## Prerequisites

In Indevolt's app: open the battery, *Settings, API*, and switch on the local API. Give the battery a fixed address in the router.

To charge or discharge at will, choose **Steered by the hub** first. To go back, choose **Use your own power**.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Indevolt** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the battery**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Battery** (%)
- **State**
- **Battery power, plus is discharging** (W)
- **Solar power** (W)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Power taken from the socket** (W)
- **Power given to the home** (W)
- **Meter, plus is buying** (W)
- **Size of the battery** (kWh)
- **Charged today** (kWh)
- **Discharged today** (kWh)
- **Charged in total** (kWh). It counts up, for the use of a day or a month.
- **Discharged in total** (kWh). It counts up, for the use of a day or a month.
- **Voltage** (V)

### Switches

- **May charge from the grid**

### Numbers

- **With the power**: 50 to 2400 W
- **Charge to**: 10 to 100 %
- **Lowest charge**: 0 to 100 %
- **Highest output**: 0 to 10800 W

### Selects

- **Works by**: Use your own power, By its schedule, Steered by the hub
- **The battery shall**: Rest, Charge, Discharge

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save the battery for the expensive hours

- **When** the electricity price is among the cheapest hours
- **Then** set *Works by* to the mode that charges or waits
- **Afterwards** set it back to the usual mode

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local service and orders as Home Assistant's *Indevolt*. That one also shows each battery pack.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Indevolt** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
