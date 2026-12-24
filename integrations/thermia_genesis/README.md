# Thermia Genesis

Thermia Atlas, Calibra, Mega and other Genesis heat pumps over Modbus: temperatures, compressor, hot water and heating comfort.

**In Home Assistant:** [thermiagenesis](https://github.com/JanJoh/thermiagenesis), from the community  
**Compared with:** version 1.3.2 (`bf955a8`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Thermia Atlas, Calibra, Mega and other Genesis heat pumps over Modbus.

## Prerequisites

Turn on the BMS connection in the heat pump's service menu and choose Modbus TCP. The heat pump needs a network cable.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Thermia Genesis** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the heat pump**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Connected through an RS485 adapter that passes on Modbus RTU**: Turn this on when the device has RS485 and is reached through an adapter that passes the bytes on as they are (Modbus RTU over TCP). Off from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Compressor speed** (rpm)
- **Brine in** (°C)
- **Brine out** (°C)
- **Supply line** (°C)
- **Outdoor** (°C)
- **Hot water, top** (°C)
- **Hot water, lower** (°C)
- **Hot water** (°C)
- **Buffer tank** (°C)
- **Compressor** (%)
- **Room** (°C)
- **From the house** (°C)
- **To the house** (°C)
- **Compressor running time** (h)
- **Electricity for heating today** (kWh)
- **Heat for heating today** (kWh)
- **Electricity for hot water today** (kWh)
- **Heat for hot water today** (kWh)

### Binary sensors

- **Alarm, class A**
- **Alarm, class B**

### Switches

- **Hot water allowed**
- **Heating allowed**

### Numbers

- **Comfort wheel**: 10 to 30 °C
- **Hot water starts at**: 30 to 60 °C
- **Hot water stops at**: 35 to 65 °C

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Hot water starts at*
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *Thermia Genesis* reads the same registers. Heat pumps with *Thermia Online* that lack Modbus are not covered. Extra mixing valves, pool and gear limits are left out. Change settings with care: a heat pump answers slowly, and small steps are best.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Thermia Genesis** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
