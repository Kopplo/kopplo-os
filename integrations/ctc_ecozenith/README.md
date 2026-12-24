# CTC EcoZenith and EcoPart

CTC EcoZenith i255, i360 and i555 heat pumps over Modbus: temperatures, status, hot water and room temperature.

**In Home Assistant:** [ctc-ecozenith-hacs](https://github.com/mskorge/ctc-ecozenith-hacs), from the community  
**Compared with:** version 0.2.3 (`8f0c573`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

CTC EcoZenith i255, i360 and i555 heat pumps over Modbus.

## Prerequisites

In the CTC's display: *Advanced*, *Settings*, *Communication*. Choose Modbus TCP, or connect RS485 to an adapter for the network. The integration is made after the i360; other models with the same menu use the same registers.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **CTC EcoZenith and EcoPart** and press **Add**.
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

- **Outdoor** (°C)
- **Hot water** (°C)
- **Supply line** (°C)
- **Supply line, wanted** (°C)
- **Return** (°C)
- **Status**
- **Out of the heat pump** (°C)
- **Into the heat pump** (°C)
- **Degree minutes**
- **Electric heater** (kW)
- **Compressor** (rps)
- **Room** (°C)
- **Tank, lower** (°C)
- **Tank, upper** (°C)
- **Power** (kW)

### Numbers

- **Room temperature, wanted**: 10 to 30 °C

### Selects

- **Hot water**: Economy, Normal, Comfort

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Room temperature, wanted* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *CTC EcoZenith* reads the same registers. An order from outside lasts five minutes in the heat pump, so the hub repeats it every two minutes; when the hub is gone the heat pump goes back to its own settings. That saves the memory of the heat pump too. Change settings with care: a heat pump answers slowly, and small steps are best.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **CTC EcoZenith and EcoPart** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
