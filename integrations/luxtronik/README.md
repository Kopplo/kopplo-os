# Luxtronik (alpha innotec, Novelan)

Heat pumps with the Luxtronik 2.1 controller over Modbus: alpha innotec, Novelan, Buderus and others. Temperatures, power, energy and shifting heat and hot water.

**In Home Assistant:** [luxtronik](https://github.com/BenPru/luxtronik), from the community  
**Compared with:** version 2026.12.22 (`185cb9c`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Heat pumps with the Luxtronik 2.1 controller over Modbus.

## Prerequisites

The controller needs software 3.90 or later. Turn on the smart home interface (Modbus TCP) in the heat pump's settings under *System setup*, and give it network.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Luxtronik (alpha innotec, Novelan)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the heat pump**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Heating**
- **Hot water status**
- **Return** (°C)
- **Return, wanted** (°C)
- **Supply line** (°C)
- **Room** (°C)
- **Outdoor** (°C)
- **Heat source in** (°C)
- **Heat source out** (°C)
- **Hot water** (°C)
- **Hot water, wanted** (°C)
- **Fault number**
- **Heat power** (W)
- **Power** (W)
- **Electricity in total** (kWh). It counts up, for the use of a day or a month.
- **Electricity for hot water** (kWh)
- **Heat in total** (kWh). It counts up, for the use of a day or a month.

### Numbers

- **Heating, fixed return temperature**: 15 to 60 °C
- **Heating, shift**: -5 to 5 K
- **Hot water, fixed temperature**: 30 to 65 °C
- **Hot water, shift**: -10 to 10 K

### Selects

- **Heating is controlled by**: The heat pump's own, Fixed temperature, Own with a shift
- **Hot water is controlled by**: The heat pump's own, Fixed temperature, Own with a shift

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Hot water, fixed temperature*
- **Afterwards** set it back

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Heating, fixed return temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's own integration and the community's *Luxtronik* read all parameters through another port that has no description from the maker. This one uses the maker's own smart home interface: fewer values, but made for control. To shift the heating after the price, choose *Own with a shift* and set the shift. Change settings with care: a heat pump answers slowly, and small steps are best.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Luxtronik (alpha innotec, Novelan)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
