# iDM heat pumps

iDM heat pumps with the Navigator 2.0 or 10 over Modbus: temperatures, power, heat, mode and room temperature.

**In Home Assistant:** [hacs-idm-heatpump](https://github.com/kodebach/hacs-idm-heatpump), from the community  
**Compared with:** the version of December 2026 (`3a12450`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

iDM heat pumps with the Navigator 2.0 or 10 over Modbus.

## Prerequisites

Turn on Modbus TCP in the Navigator, under *Building management system*, and allow writing if you want to control.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **iDM heat pumps** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the heat pump**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outdoor** (°C)
- **Fault number**
- **Heat storage** (°C)
- **Hot water, bottom** (°C)
- **Hot water, top** (°C)
- **Supply line** (°C)
- **Return** (°C)
- **Heat source in** (°C)
- **Heat source out** (°C)
- **Heating circuit A** (°C)
- **Room** (°C)
- **Heat power** (W)
- **Power** (W)
- **Heat in total** (kWh). It counts up, for the use of a day or a month.

### Numbers

- **Solar surplus for the heat pump**: 0 to 20 kW
- **Hot water, wanted**: 35 to 60 °C
- **Room temperature, circuit A**: 15 to 30 °C

### Selects

- **Mode**: Standby, Automatic, Away, Holiday, Only hot water, Only heating and cooling

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Hot water, wanted*
- **Afterwards** set it back

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Mode* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *iDM heat pump* reads the same registers. Zones, cooling circuits and more than one heating circuit are left out. *Solar surplus* tells the heat pump how much sun is left over; an automation can set it from your solar integration. Change settings with care: a heat pump answers slowly, and small steps are best.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **iDM heat pumps** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
